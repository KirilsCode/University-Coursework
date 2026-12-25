text = input('Введіть рядок: ')
ch = input('Введіть символ: ')
words = text.split()


def deletefirstletter(word):
    if len(word) > 0 and word[0].lower() == ch.lower():
        return word[1:]
    else:
        return word

wordsnew = [deletefirstletter(words[i]) for i in range(len(words))]
newstr = ' '.join(wordsnew)
print(newstr)


#Bear ball apple Banana bike Door bee carrot
#B