#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_STRING_LENGTH 6

struct package
{
    char* id;
    int weight;
};

typedef struct package package;

struct post_office
{
    int min_weight;
    int max_weight;
    package* packages;
    int packages_count;
};

typedef struct post_office post_office;

struct town
{
    char* name;
    post_office* offices;
    int offices_count;
};

typedef struct town town;



void print_all_packages(town t) {
    printf("%s:\n", t.name);
    for (int i = 0; i < t.offices_count; i++) {
        printf("\t%d:\n", i);
        post_office *off = &t.offices[i];
        for (int j = 0; j < off->packages_count; j++) {
            printf("\t\t%s\n", off->packages[j].id);
        }
    }
}

void send_all_acceptable_packages(town* source, int source_office_index, town* target, int target_office_index) {
    post_office *src = &source->offices[source_office_index];
    post_office *dst = &target->offices[target_office_index];
    if (src->packages_count == 0) return;

    package *accepted = NULL;
    int accepted_count = 0;
    package *rejected = NULL;
    int rejected_count = 0;

    for (int i = 0; i < src->packages_count; i++) {
        package *p = &src->packages[i];
        if (p->weight >= dst->min_weight && p->weight <= dst->max_weight) {
            accepted = realloc(accepted, (accepted_count + 1) * sizeof(package));
            accepted[accepted_count++] = *p;
        } else {
            rejected = realloc(rejected, (rejected_count + 1) * sizeof(package));
            rejected[rejected_count++] = *p;
        }
    }

    if (accepted_count > 0) {
        dst->packages = realloc(dst->packages, (dst->packages_count + accepted_count) * sizeof(package));
        for (int i = 0; i < accepted_count; i++) {
            dst->packages[dst->packages_count + i] = accepted[i];
        }
        dst->packages_count += accepted_count;
    }

    /* replace source packages with rejected ones */
    if (rejected_count > 0) {
        src->packages = realloc(src->packages, rejected_count * sizeof(package));
        for (int i = 0; i < rejected_count; i++) src->packages[i] = rejected[i];
        src->packages_count = rejected_count;
    } else {
        free(src->packages);
        src->packages = NULL;
        src->packages_count = 0;
    }

    free(accepted);
    free(rejected);
}

town town_with_most_packages(town* towns, int towns_count) {
    int best_idx = 0;
    int best_total = -1;
    for (int i = 0; i < towns_count; i++) {
        int total = 0;
        for (int j = 0; j < towns[i].offices_count; j++) total += towns[i].offices[j].packages_count;
        if (total > best_total) {
            best_total = total;
            best_idx = i;
        }
    }
    return towns[best_idx];
}

town* find_town(town* towns, int towns_count, char* name) {
    for (int i = 0; i < towns_count; i++) {
        if (strcmp(towns[i].name, name) == 0) return &towns[i];
    }
    return NULL;
}

int main()
{
    int towns_count;
    scanf("%d", &towns_count);
    town* towns = malloc(sizeof(town)*towns_count);
    for (int i = 0; i < towns_count; i++) {
        towns[i].name = malloc(sizeof(char) * MAX_STRING_LENGTH);
        scanf("%s", towns[i].name);
        scanf("%d", &towns[i].offices_count);
        towns[i].offices = malloc(sizeof(post_office)*towns[i].offices_count);
        for (int j = 0; j < towns[i].offices_count; j++) {
            scanf("%d%d%d", &towns[i].offices[j].packages_count, &towns[i].offices[j].min_weight, &towns[i].offices[j].max_weight);
            towns[i].offices[j].packages = malloc(sizeof(package)*towns[i].offices[j].packages_count);
            for (int k = 0; k < towns[i].offices[j].packages_count; k++) {
                towns[i].offices[j].packages[k].id = malloc(sizeof(char) * MAX_STRING_LENGTH);
                scanf("%s", towns[i].offices[j].packages[k].id);
                scanf("%d", &towns[i].offices[j].packages[k].weight);
            }
        }
    }
    int queries;
    scanf("%d", &queries);
    char town_name[MAX_STRING_LENGTH];
    while (queries--) {
        int type;
        scanf("%d", &type);
        switch (type) {
        case 1:
            scanf("%s", town_name);
            town* t = find_town(towns, towns_count, town_name);
            print_all_packages(*t);
            break;
        case 2:
            scanf("%s", town_name);
            town* source = find_town(towns, towns_count, town_name);
            int source_index;
            scanf("%d", &source_index);
            scanf("%s", town_name);
            town* target = find_town(towns, towns_count, town_name);
            int target_index;
            scanf("%d", &target_index);
            send_all_acceptable_packages(source, source_index, target, target_index);
            break;
        case 3:
            printf("Town with the most number of packages is %s\n", town_with_most_packages(towns, towns_count).name);
            break;
        }
    }
    return 0;
}

