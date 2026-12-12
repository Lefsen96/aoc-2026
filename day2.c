#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#define VALID_WAYPOINTS "roygbv"

int get_distance(int a, int b);

int main() {
    FILE *input = fopen("day_2_input.txt", "r");
    if (!input) {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }

    int count[6] = {0}; // roygbv

    int prev = 'r';
    int curr;
    int total = 0;
    while ((curr = fgetc(input)) != EOF) {
        if (!strchr(VALID_WAYPOINTS, curr)) {
            printf("Invalid waypoint: %c", curr);
            continue;
        }

        ptrdiff_t i = strchr(VALID_WAYPOINTS, curr) - VALID_WAYPOINTS;
        count[i]++;

        int distance = get_distance(prev, curr);
        if (distance == -1) {
            fprintf(stderr, "Invalid waypoint encountered\n");
            continue;
        }
        total += distance;
        prev = curr;
    }
    fclose(input);

    printf("%d\n", total);

    printf("%d\n", count[0]);

    return 0;
}

int get_distance(int a, int b) {
    char* a_pos = strchr(VALID_WAYPOINTS, a);
    char* b_pos = strchr(VALID_WAYPOINTS, b);
    if (!a_pos || !b_pos) {
        return -1;
    }
    ptrdiff_t result = b_pos - a_pos;
    result = (result + 6) % 6;
    return result == 0 ? 6 : result;
}
