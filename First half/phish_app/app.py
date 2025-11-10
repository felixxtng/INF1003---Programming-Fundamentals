from flask import Flask, render_template, request
import re

app = Flask(__name__)

# -----------------------------
# Scoring config (your code)
# -----------------------------
KEYWORDS = {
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
        # sender
        sender_hits = list(pattern.finditer(sender or ""))
        if sender_hits:
            detected_in_sender.append(label)
            total_score += base * len(sender_hits)

        # subject
        subj_hits = list(pattern.finditer(subject or ""))
        if subj_hits:
            detected_in_subject.append(label)
            total_score += base * SUBJECT_MULTIPLIER * len(subj_hits)

        # body
        body_hits = list(pattern.finditer(body or ""))
        if body_hits:
            detected_in_body.append(label)
            total_score += base * len(body_hits)

            early_hits = [x for x in body_hits if x.start() < EARLY_BODY_MAX_CHARS]
            total_score += base * (EARLY_BODY_BONUS - 1.0) * len(early_hits)

    return {
        "detected_in_sender": sorted(set(detected_in_sender)),
        "detected_in_subject": sorted(set(detected_in_subject)),
        "detected_in_body": sorted(set(detected_in_body)),
        "total_score": round(total_score, 2),
    }

# -----------------------------
# Routes
# -----------------------------
@app.route("/", methods=["GET", "POST"])
def index():
    result = None
    if request.method == "POST":
        sender = request.form.get("email_address", "") or ""
        body = request.form.get("email_content", "") or ""
        subject = ""  # your form has no subject field; leave empty or add one later
        result = score_email(sender, subject, body)
    return render_template("index.html", result=result)

@app.get("/health")
def health():
    return {"status": "ok"}

if __name__ == "__main__":
    # Run: python app.py
    app.run(host="127.0.0.1", port=5000, debug=True)
    