import csv
import time
from random import randint

# Test for recursive cache use - unfinished due to decision against testing with recursive algorithms
def logged_quicksort(array, starting_address):
    access_array = []
    access_array.append([time.time_ns(), 'R', starting_address, ''])
    if len(array) < 2:
        return array, access_array
    else:
        access_array.append([time.time_ns(), 'W', starting_address + 1 + len(array), array[0]])
        pivot = array[0]
        left_array = []
        for num in array[1:]:
            if num < pivot:
                left_array.append(num)
        right_array = []
        for num in array[1:]:
            if num >= pivot:
                right_array.append(num)
        left_side, left_side_access = logged_quicksort(left_array, starting_address + 100)
        right_side, right_side_access = logged_quicksort(right_array, starting_address + 200)
        result_array = left_side + [pivot] + right_side
        access_array += left_side_access
        access_array += right_side_access
        return result_array, access_array


# Generate array of random numbers with $size numbers
# Numbers are in the range of a 32 bit unsigned integer: 0 - 4294967295
def generate_random_array(size):
    output = []
    for n in range(0, size):
        output.append(randint(0, 4294967295))
    return output
# format of access_array elements [timestamp, 'W'/'R', address, value if write]
def write_access_csv(access_array):
    sorted_accesses = sorted(access_array, key=lambda access: access[0])
    with open("test.csv", 'w', newline='') as output_file:
        writer = csv.writer(output_file)
        for access in sorted_accesses:
            writer.writerow([access[1], access[2], access[3]])



random_array = generate_random_array(100)
sorted_array, access_array = logged_quicksort(random_array, 0)
write_access_csv(access_array)
