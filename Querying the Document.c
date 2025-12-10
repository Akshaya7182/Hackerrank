
char* kth_word_in_mth_sentence_of_nth_paragraph(char**** document, int k, int m, int n) {
    return document[n-1][m-1][k-1];
}

char** kth_sentence_in_mth_paragraph(char**** document, int k, int m) { 
    return document[m-1][k-1];
}

char*** kth_paragraph(char**** document, int k) {
    return document[k-1];
}

char**** get_document(char* text) {
    // count paragraphs
    int paragraph_count = 0;
    if (text[0] != '\0') {
        paragraph_count = 1;
        for (char *p = text; *p; p++) if (*p == '\n') paragraph_count++;
    }

    char *text_copy = strdup(text);
    char *para_save = NULL;
    char *para_token = strtok_r(text_copy, "\n", &para_save);

    char ****document = malloc(paragraph_count * sizeof(char***));
    int p_idx = 0;

    while (para_token) {
        // count sentences in paragraph (count '.' chars)
        int sent_count = 0;
        for (char *q = para_token; *q; q++) if (*q == '.') sent_count++;

        document[p_idx] = malloc(sent_count * sizeof(char**));

        const char *start = para_token;
        const char *ptr = para_token;
        int s_idx = 0;
        while (*ptr) {
            if (*ptr == '.') {
                int len = ptr - start;
                // extract sentence substring
                char *sentence = malloc(len + 1);
                strncpy(sentence, start, len);
                sentence[len] = '\0';

                // count words
                int word_count = 0;
                if (len > 0) {
                    char *tmp = strdup(sentence);
                    char *w = strtok(tmp, " ");
                    while (w) {
                        word_count++;
                        w = strtok(NULL, " ");
                    }
                    free(tmp);
                }

                document[p_idx][s_idx] = malloc((word_count) * sizeof(char*));

                if (word_count > 0) {
                    char *tmp2 = strdup(sentence);
                    char *tok = strtok(tmp2, " ");
                    int widx = 0;
                    while (tok) {
                        document[p_idx][s_idx][widx] = malloc(strlen(tok) + 1);
                        strcpy(document[p_idx][s_idx][widx], tok);
                        widx++;
                        tok = strtok(NULL, " ");
                    }
                    free(tmp2);
                }

                free(sentence);
                s_idx++;
                start = ptr + 1;
            }
            ptr++;
        }

        para_token = strtok_r(NULL, "\n", &para_save);
        p_idx++;
    }

    free(text_copy);
    return document;
}


