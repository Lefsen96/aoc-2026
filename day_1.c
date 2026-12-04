#include <stdio.h>
#include <stdlib.h>

// Task: Identify the three most common numbers in list. Return the product of these numbers
// Input: Day_1_input.txt
// Need to read file and count numbers. If largest number is small, we can use an array. If not, hash table.

#define MAX_ARRAY_SIZE 10000

int main () {
    FILE *file = fopen("day_1_input.txt", "r"); 

    char buffer[100];

    if (!file) {
        fprintf(stderr, "Not able to open file\n");
        return 1;
    }

    // Find max number
    int max_number = 0;
    int curr;
    while (fgets(buffer, sizeof(buffer), file)) {
        sscanf(buffer, "%d", &curr);
        if (curr < 0) {
            fprintf(stderr, "Negative id in list\n");
            return 1;
        }
        max_number = curr > max_number ? curr : max_number;
    }

    printf("The largest number is %d\n", max_number);
    if (max_number > MAX_ARRAY_SIZE) {
        fprintf(stderr, "Array would be larger than allowed size. Consider different approach");
        return 1;
    }

    int *numbers = malloc((max_number + 1) * sizeof(int));
    if (!numbers) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    rewind(file);
    while (fgets(buffer, sizeof(buffer), file)) {
        sscanf(buffer, "%d", &curr);
        numbers[curr] += 1;
    }

    int first_num, second_num, third_num;
    int first_count = 0, second_count = 0, third_count = 0;

    int count;
    for (int i = 0; i < max_number + 1; i++) {
        count = numbers[i];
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
    printf("The product of the three most common numbers is %d\n", first_num*second_num*third_num);

    fclose(file);
    return 0;
}
