
int main()
{
    int total_number_of_shelves;
    scanf("%d", &total_number_of_shelves);
    
    int total_number_of_queries;
    scanf("%d", &total_number_of_queries);

    total_number_of_books = calloc(total_number_of_shelves, sizeof(int));
    total_number_of_pages = calloc(total_number_of_shelves, sizeof(int*));
    
    while (total_number_of_queries--) {
        int type_of_query;
        scanf("%d", &type_of_query);
        
        if (type_of_query == 1) {
            int x, y;
            scanf("%d %d", &x, &y);
            int new_count = total_number_of_books[x] + 1;
            int *tmp = realloc(total_number_of_pages[x], new_count * sizeof(int));
            if (tmp == NULL) return 0;
            total_number_of_pages[x] = tmp;
            total_number_of_pages[x][new_count - 1] = y;
            total_number_of_books[x] = new_count;

