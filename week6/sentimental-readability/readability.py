from cs50 import get_string

text = get_string("Text: ")

# count letters
l = sum(1 for i in text if i.isalpha())
# count words
w = sum(1 for i in text if i.isspace()) + 1
# count sentences
punc = '.!?'
s = sum(1 for i in text if i in punc)

# the Coleman-Liau index
L = (l / w) * 100
S = (s / w) * 100
index = round(0.0588 * L - 0.296 * S - 15.8)

# print
if 1 < index < 16:
    print(f"Grade {index}")
elif index <= 1:
    print("Before Grade 1")
elif index >= 16:
    print("Grade 16+")
