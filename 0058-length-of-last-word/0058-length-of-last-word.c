int lengthOfLastWord(char* s) {
    int length = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] != ' ') {
            // Reset count if this is the start of a new word after a space
            if (i > 0 && s[i - 1] == ' ') {
                length = 1;
            } else {
                length++;
            }
        }
    }

    return length;
}
