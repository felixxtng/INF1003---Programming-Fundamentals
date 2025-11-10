# import regex module
import re

# Keywords: label -> (regex, weight)
# ?: is a non-capturing group
# \w is a word character (alphanumeric + _)
# \W is a non-word character
# \b is a word boundary, i.e. the position between a word character and a non-word character

KEYWORDS = {
    #label: (regex pattern, base)
    "urgent": (r"urgent|immediately|asap", 2.0),
    "verify account": (r"verify(?:\W+(?:your|the))?\W+account", 2.5),
    "congratulations": (r"\bcongratulations\b", 3.0),
    "link": (r"click(?:\W+(?:on\W*this|the))?\W+link|link", 2.0),
    "account": (r"\baccount\b", 1.5),
    "reset": (r"\breset\b", 1.5),
    "password": (r"\bpassword\b|passcode", 2.5),
    "click here": (r"click\W+here", 3.0),
    "confirm": (r"\bconfirm\b", 1.5),
    "invoice": (r"\binvoice\b", 1.0),
    "security alert": (r"security\W+alert|unusual\W+sign[- ]?in", 3.0),
}   

SUBJECT_MULTIPLIER = 2.0
EARLY_BODY_BONUS = 1.5
EARLY_BODY_MAX_CHARS = 50

# Compile regex patterns from keywords dictionary
COMPILED = {
    label: (re.compile(pat, re.IGNORECASE), weight)
    for label, (pat, weight) in KEYWORDS.items()
}

def score_email(sender, subject, body):
    detected_in_sender = []
    detected_in_subject = []
    detected_in_body = []
    total_score = 0.0

    for label, (pattern, base) in COMPILED.items():
        # sender check
        sender_hits = list(pattern.finditer(sender or ""))
        if sender_hits:
            detected_in_sender.append(label)
            total_score += base * len(sender_hits)  # simple score

        # subject check
        subj_hits = list(pattern.finditer(subject or ""))
        if subj_hits:
            detected_in_subject.append(label)
            total_score += base * SUBJECT_MULTIPLIER * len(subj_hits)

        # body check
        body_hits = list(pattern.finditer(body or ""))
        if body_hits:
            detected_in_body.append(label)
            total_score += base * len(body_hits)

            # early body bonus
            early_hits = [x for x in body_hits if x.start() < EARLY_BODY_MAX_CHARS]
            total_score += base * (EARLY_BODY_BONUS - 1.0) * len(early_hits)

    return {
        "detected_in_sender": detected_in_sender,
        "detected_in_subject": detected_in_subject,
        "detected_in_body": detected_in_body,
        "total_score": round(total_score, 2),
    }


# quick demo
if __name__ == "__main__":
    sender = "urgent@fakesite.com"
    subject = "Security alert: verify the account now"
    body = (
        "Hi,\nWe detected unusual sign-in activity. "
        "Please click here to confirm your password immediately. Urgent. Urgent"
        "Click on this link."
    )

    result = score_email(sender, subject, body)

    print("Detected in sender:", result["detected_in_sender"])
    print("Detected in subject:", result["detected_in_subject"])
    print("Detected in body:", result["detected_in_body"])
    print("Total score:", result["total_score"])