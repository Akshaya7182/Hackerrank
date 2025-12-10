

int lexicographic_sort(const char* a, const char* b) {
    return strcmp(a, b);
}

int lexicographic_sort_reverse(const char* a, const char* b) {
    return strcmp(b, a);
}

static int distinct_count(const char *s) {
    int seen = 0;
    for (int i = 0; s[i]; i++) seen |= 1 << (s[i] - 'a');
    int cnt = 0;
    while (seen) { cnt += seen & 1; seen >>= 1; }
    return cnt;
}

int sort_by_number_of_distinct_characters(const char* a, const char* b) {
    int da = distinct_count(a);
    int db = distinct_count(b);
    if (da != db) return da - db;
    return strcmp(a, b);
}

int sort_by_length(const char* a, const char* b) {
    int la = strlen(a);
    int lb = strlen(b);
    if (la != lb) return la - lb;
    return strcmp(a, b);
}

void string_sort(char** arr,const int len,int (*cmp_func)(const char* a, const char* b)){
    for (int i = 0; i < len - 1; i++) {
        for (int j = 0; j < len - 1 - i; j++) {
            if (cmp_func(arr[j], arr[j+1]) > 0) {
                char *tmp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = tmp;
            }
        }
    }
}

