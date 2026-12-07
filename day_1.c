#include <stdio.h>
#include <stdlib.h>

// Task: Identify the three most common numbers in list. Return the product of these numbers
// Input: Day_1_input.txt
// Need to read file and count numbers. If largest number is small, we can use an array. If not, hash table.

#define MAX_ARRAY_SIZE 10000
#define N_COMMONS 3
#define N_RARES 3

int insert_right_shift(int* list, size_t size, int value, size_t target_index);

int main () {
    FILE *file = fopen("day_1_input.txt", "r"); 
    int counts[MAX_ARRAY_SIZE] = {0};
    char buffer[100];

    if (!file) {
        fprintf(stderr, "Not able to open file\n");
        return 1;
    }

    int curr;
    int max_number = 0;
    while (fgets(buffer, sizeof(buffer), file)) {
        if (sscanf(buffer, "%d", &curr) != 1) {
            fprintf(stderr, "Parsing error\n");
            fclose(file);
            return 1;
        }
        if (curr < 0) {
            fprintf(stderr, "Negative id in list\n");
            fclose(file);
            return 1;
        }
        if (curr >= MAX_ARRAY_SIZE) {
            fprintf(stderr, "Number larger than allowed array size\n");
            fclose(file);
            return 1;
        }
        max_number = curr > max_number ? curr : max_number;
        counts[curr]++;
    }

    int freq_nums[N_COMMONS] = {0};
    int freq_counts[N_COMMONS] = {0};
    int rare_nums[N_RARES];
    int rare_counts[N_RARES];

    for (int i = 0; i < N_RARES; i++) {
        rare_nums[i] = -1;
        rare_counts[i] = -1;
    }

    int count;
    for (int i = 0; i <= max_number; i++) {
        count = counts[i];
        if (count == 0) {
            continue;
        }
        for (int j = 0; j < N_COMMONS; j++) {
            if (count > freq_counts[j]) {
                insert_right_shift(freq_counts, sizeof(freq_counts), count, j);
                insert_right_shift(freq_nums, sizeof(freq_nums), i, j);
                break;
            }
        }

        for (int j = 0; j < N_RARES; j++) {
            if (rare_counts[j] == -1 || count < rare_counts[j]) {
                insert_right_shift(rare_counts, sizeof(rare_counts), count, j);
                insert_right_shift(rare_nums, sizeof(rare_nums), i, j);
                break;
            }
        }
    }

    printf("%d, %d, %d\n", freq_nums[0], freq_nums[1], freq_nums[2]);
    printf("The product of the three most common numbers is %lld\n", 
            (long long)freq_nums[0]*freq_nums[1]*freq_nums[2]);
    printf("%d, %d, %d\n", rare_nums[0], rare_nums[1], rare_nums[2]);
    printf("The product of the three least common numbers is %lld\n", 
            (long long)rare_nums[0]*rare_nums[1]*rare_nums[2]);

    fclose(file);
    return 0;
}

int insert_right_shift(int* list, size_t size, int value, size_t target_index) {
    if (!list) {
        return 1;
    }
    size_t n = size / sizeof(list[0]);
    if (target_index >= n) {
        return 1;
    }
    size_t i = n - 1; 
    while (i > target_index) {
        list[i] = list[i - 1];
        i--;
    }
    list[i] = value;
    return 0;
}
