from cs50 import get_string
import re


pattern = r'^(\d{13}|\d{15}|\d{16})$'

AmeX = [34, 37]
Master = [51, 52, 53, 54, 55]

# check input in correct length
n = get_string("Number: ")
n = re.sub(r'\D', '', n)
if re.fullmatch(pattern, n):
    # Luhn’s Algorithm
    sum1 = 0
    sum2 = 0
    reversed_n = ''.join(reversed(n))
    for i in range(0, len(reversed_n), 2):
        sum1 += int(reversed_n[i])
    for i in range(1, len(reversed_n), 2):
        if int(reversed_n[i]) * 2 < 10:
            sum2 += int(reversed_n[i]) * 2
        else:
            prod = str(int(reversed_n[i]) * 2)
            sum2 += int(prod[0]) + int(prod[1])
    total = sum1 + sum2

    if total % 10 == 0:
        if len(n) == 13 or 16 and int(n[0]) == 4:
            print("VISA")
        elif len(n) == 15 and int(n[0]+n[1]) in AmeX:
            print("AMEX")
        elif len(n) == 16 and int(n[0]+n[1]) in Master:
            print("MASTERCARD")
        else:
            print("INVALID")
    else:
        print("INVALID")
else:
    print("INVALID")
