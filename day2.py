from collections import Counter

waypoints = "oygbvr"
input_path = "day_2_input.txt"

def calculate_total(program):
    cnt = Counter(program)

    total = 0
    distance = 6
    for c in waypoints[::-1]:
        a = cnt.get(c)
        if (a):
            total += distance + 6*(a-1)
            distance = 5
            continue
        distance -= 1

    return(total)


with open("day2_test.txt", "r") as file:
    for line in file:
        program, result = line.strip().split(",")
        total = calculate_total(program)
        print(f"Expected: {result}, Result: {total}")

with open(input_path, "r") as file:
    program = file.read().strip()

print(calculate_total(program))
