#include <stdio.h>
#include <stdlib.h>

// Task: Identify the three most common numbers in list. Return the product of these numbers
// Input: Day_1_input.txt
// Need to read file and count numbers. If largest number is small, we can use an array. If not, hash table.

#define MAX_ARRAY_SIZE 10000
#define N_MOST_FREQUENT 3

void shift_list(int* to_shift, int list_length, int new_value, int index);

int main () {
    FILE *file = fopen("day_1_input.txt", "r"); 
    int *counts[MAX_ARRAY_SIZE];
    char buffer[100];

    if (!file) {
        fprintf(stderr, "Not able to open file\n");
        return 1;
    }

    int curr;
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
            fprintf(stderr, "Number larger than allowed array size\n"));
            fclose(file);
            return 1;
        }
        counts[curr]++;
    }

    int most_frequent_numbers[N_MOST_FREQUENT];
    int most_frequent_counts[N_MOST_FREQUENT];

    int count;
    for (int i = 0; i < max_number + 1; i++) {
        count = counts[i];
        printf("%d %d\n", i, count);
        if (count > first_count) {
            third_num = second_num;
            third_count = second_count;
            second_num = first_num;
            second_count = first_count;
            first_num = i;
            first_count = count;
        } else if (count > second_count) {
            third_num = second_num;
            third_count = second_count;
            second_num = i;
            second_count = count;
        } else if (count > third_count) {
            third_num = i;
            third_count = count;
        }
    }

    printf("%d, %d, %d\n", first_num, second_num, third_num);
    printf("%d, %d, %d\n", first_count, second_count, third_count);
    printf("The product of the three most common numbers is %d\n", 
            first_num*second_num*third_num);

    fclose(file);
    return 0;
}

int insert(int* to_shift, int list_length, int value, int target) {
    if (target < 0 || target >= list_lenght) {
        return 1;
    }
   int index = list_length - 1; 
   while (index > target && and index > 0) {

   }
}
