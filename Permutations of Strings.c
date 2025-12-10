#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int next_permutation(int n, char **s)
{
	if (n < 2) return 0;
    int i = n - 2;
    while (i >= 0 && strcmp(s[i], s[i+1]) >= 0) i--;
    if (i < 0) return 0;
    int j = n - 1;
    while (j > i && strcmp(s[j], s[i]) <= 0) j--;
    char *tmp = s[i];
    s[i] = s[j];
    s[j] = tmp;
    int l = i + 1, r = n - 1;
    while (l < r) {
        tmp = s[l];
        s[l] = s[r];
        s[r] = tmp;
        l++; r--;
    }
    return 1;
}


