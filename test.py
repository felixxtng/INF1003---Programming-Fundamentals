'''
Task Description:
In this task, you will develop a program to compute all the leap years within a 
specified time period. The user will input a start year and an end year. 
Your task is to determine how many leap years are included in this period and 
print out those leap years. 

The rule for determining leap years is as follows:
	. A year is called a leap year, if the year is perfectly divisible by 4 - except 
       for years which are both divisible by 100 and not divisible by 400. The second 
       part of the rule effects century years. 
       For example; the century years 1600 and 2000 are leap years, 
       but the century years 1700, 1800, and 1900 are not. This means that three times 
       out of every 400 years there are 8 years between leap years.

More information about the leap years rule can be found online. 

Input: Two numbers (one is the start year, and another is the end year)
Output: The number of leap years and all the leap years (Your output should be in one line)
Note: In case of invalid input, print the message "Your input is invalid!".

Running Examples:

'''
import sys
def LeapYearCalculator():
    num = 0
    try:
        if len(sys.argv)<3:
               print("Your input is invalid!")
               return
        start = int(sys.argv[1])
        end = int(sys.argv[2])
        leap_years = []
          
        if start > end:
              print("Your input is invalid!")
              return
              
        for y in range(start, end + 1):
                  if (y % 4 == 0 and y % 100 != 0) or (y % 400 == 0):
                         leap_years.append(y)     
        num = len(leap_years)
        leap_years_str = ", ".join(str(y) for y in leap_years)
        print(f"The number of Leap Years is {num}, the Leap Years are {leap_years_str}")
    
    except ValueError:
        print("Your input is invalid!")

if __name__ == '__main__':
    LeapYearCalculator()