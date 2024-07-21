#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "project.hpp"
#define INITIAL_BUFFER_SIZE 1024
#define MAX_LINE_LENGTH 1024
#define CYCLES_DEFAULT 10000
#define DIRECTMAPPED_DEFAULT true
#define CACHELINE_SIZE_DEFAULT 8
#define CACHELINES_DEFAULT 16
#define CACHELATENCY_DEFAULT 10
#define MEMORYLATENCY_DEFAULT 200


/**
 * Return Tuple for string_to_uint32 function
 */
struct Uint32_and_endptr {
    uint32_t number;
    char *endptr;
};

/**
 * External Function that actually sumulates all Requests
 * @param cycles: int - the number of cycles the cpu should run before abborting
 * @param directMapped: int - 0 = cache is fully associative; 1 = cache is directly mapped
 * @param cacheLines: unsigned - the number of cachelines
 * @param cacheLineSize: unsigned - the size of the cachelines in bytes
 * @param cacheLatency: unsigned - the number of cycles needed to read/ write to the cache
 * @param memoryLatency: unsigned - the number of cycles needed to read/ write to the memory
 * @param numRequests: size_t - the number of requests parsed
 * @param requests: Request* - the requests to be processed 
 * @param tracefile: const char* - the path of the file that is to become the tracefile (optional)
 */
#ifdef __cplusplus
extern "C" {
#endif

struct Result run_simulation(int cycles, int directMapped, unsigned cacheLines, unsigned cacheLineSize,
                             unsigned cacheLatency, unsigned memoryLatency, size_t numRequests,
                             struct Request *requests, const char *tracefile);

#ifdef __cplusplus
}
#endif

/**
 * Returns whether or not n is a power of two, with log2(n) > 0
 */
bool isPowerOf2_greater_1(int n) {
    if (n < 2) {
        return false;
    }
    // A number is a power of 2 if it has exactly one bit set in its binary representation
    return (n & (n - 1)) == 0;
}

/**
 * Converts a string into a uint32
 * @param str: const char* - the string to be converted
 * @return a struct that contains both the uint32 that was converted from the string
 *         and a pointer to the char after the converted number
 */
struct Uint32_and_endptr string_to_uint32(const char *str) {
    char *endptr;
    errno = 0; // To distinguish success/failure after the call
    unsigned long value;
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        value = strtoul(str, &endptr, 16);
    } else {
        value = strtoul(str, &endptr, 10);
    }

    // Check for various possible errors
    if ((errno == ERANGE && (value == ULONG_MAX || value == 0)) || (errno != 0 && value == 0)) {
        perror("strtoul");
        exit(EXIT_FAILURE);
    }

    if (endptr == str) {
        fprintf(stderr, "No digits were found\n");
        exit(EXIT_FAILURE);
    }

    // If the value is out of range for uint32_t, handle the error
    if (value > UINT32_MAX) {
        fprintf(stderr, "Value out of range for uint32_t\n");
        exit(EXIT_FAILURE);
    }

    struct Uint32_and_endptr ret;

    ret.endptr = endptr;
    ret.number = (uint32_t)value;

    return ret;
}

/**
 * counts the number of lines in a file
 * @param filename: char* - the location of the file
 */
size_t countlines(char *filename) {
    // count the number of lines in the file called filename
    FILE *program_file = NULL;
    program_file = fopen(filename, "r");

    if (!program_file) {
        fprintf(stderr, "Error opening file (1)\n");
        exit(EXIT_FAILURE);
    }

    char *line = NULL;
    size_t len = 0;
    __ssize_t read;
    size_t lines = 0;

    while ((read = getline(&line, &len, program_file)) != -1) {
        lines++;
    }
    fclose(program_file);
    if (line) {
        free(line);
    }
    return lines;
}

/**
 * reads in all lines from a file 
 * @param filename: char* - the location of the file
 * @param line_count: size_t* - pointer to store the number of lines read
 * @return an array of strings, each representing a line from the file
 */
char** read_file_lines(const char* filename, size_t* line_count) {
    // Open the file for reading
    FILE *file = fopen(filename, "r");
    if (!file) {
        // Print error message if file cannot be opened
        perror("Failed to open file");
        return NULL;
    }

    // Initialize variables
    size_t buffer_size = INITIAL_BUFFER_SIZE;  // Initial buffer size for reading lines
    size_t lines_capacity = 10;  // Initial capacity for the lines array
    size_t lines_size = 0;  // Number of lines read

    // Allocate memory for the lines array
    char **lines = (char**)malloc(lines_capacity * sizeof(char*));
    if (!lines) {
        // Print error message and clean up if memory allocation fails
        perror("Failed to allocate memory");
        fclose(file);
        return NULL;
    }

    // Allocate memory for the buffer used to read lines
    char *buffer = (char*)malloc(buffer_size);
    if (!buffer) {
        // Print error message and clean up if memory allocation fails
        perror("Failed to allocate buffer");
        fclose(file);
        free(lines);
        return NULL;
    }

    // Read lines from the file
    while (fgets(buffer, buffer_size, file)) {
        size_t len = strlen(buffer);  // Length of the current line

        // Reallocate buffer if the line is too long
        while (buffer[len - 1] != '\n' && !feof(file)) {
            buffer_size *= 2;  // Double the buffer size
            buffer = (char*)realloc(buffer, buffer_size);
            if (!buffer) {
                // Print error message and clean up if memory reallocation fails
                perror("Failed to reallocate buffer");
                fclose(file);
                for (size_t i = 0; i < lines_size; i++) {
                    free(lines[i]);
                }
                free(lines);
                return NULL;
            }
            if (fgets(buffer + len, buffer_size - len, file)) {
                len += strlen(buffer + len);  // Update the length of the line
            }
        }

        // Reallocate lines array if necessary
        if (lines_size >= lines_capacity) {
            lines_capacity *= 2;  // Double the capacity
            lines = (char**)realloc(lines, lines_capacity * sizeof(char*));
            if (!lines) {
                // Print error message and clean up if memory reallocation fails
                perror("Failed to reallocate lines");
                fclose(file);
                free(buffer);
                for (size_t i = 0; i < lines_size; i++) {
                    free(lines[i]);
                }
                free(lines);
                return NULL;
            }
        }

        // Allocate memory for the new line
        lines[lines_size] = (char*)malloc((len + 1) * sizeof(char));
        if (!lines[lines_size]) {
            // Print error message and clean up if memory allocation fails
            perror("Failed to allocate memory for line");
            fclose(file);
            free(buffer);
            for (size_t i = 0; i < lines_size; i++) {
                free(lines[i]);
            }
            free(lines);
            return NULL;
        }

        // Copy the buffer content to the new line
        strcpy(lines[lines_size], buffer);
        lines_size++;  // Increment the number of lines read
    }

    // Clean up
    free(buffer);
    fclose(file);

    // Store the number of lines read in the provided pointer
    *line_count = lines_size;
    return lines;  // Return the array of lines
}


struct Request *convert_lines_to_requests(char **lines, size_t num_lines) {
    // Allocate memory for the array of Request structs
    struct Request *requests = (struct Request *) malloc(num_lines * sizeof(struct Request));
    if (!requests) {
        perror("Failed to allocate memory for requests");

        for (int j = 0; j < num_lines; j++) {
            free(lines[j]);
        }
        free(lines);

        exit(EXIT_FAILURE);
    }

    // Iterate over each line in the file
    for (size_t i = 0; i < num_lines; i++) {
        char* line = lines[i];
        uint32_t data = 0; // Initialize data to 0

        // Skip empty lines or lines with only line break characters (LF or CR)
        if (line[0] == 0xA || line[0] == 0xD || line[0] == '\0') {
            continue;
        }

        int we;
        // Determine if the line is a write ('W') or read ('R') operation
        if (line[0] == 'W') {
            we = 1;
        } else if (line[0] == 'R') {
            we = 0;
        } else {
            // Print error and exit if the line does not start with 'W' or 'R'
            fprintf(stderr, "Error in file (1)\n");

            for (int j = 0; j < num_lines; j++) {
                free(lines[j]);
            }
            free(lines);
            free(requests);

            exit(EXIT_FAILURE);
        }

        line++; // Move past the 'W' or 'R' character

        // Check for the required comma following the 'W' or 'R'
        if (line[0] != ',') {
            fprintf(stderr, "Error in file (2)\n");

            for (int j = 0; j < num_lines; j++) {
                free(lines[j]);
            }
            free(lines);
            free(requests);

            exit(EXIT_FAILURE);
        }

        line++; // Move past the comma

        // Parse the address
        struct Uint32_and_endptr addr_and_ptr = string_to_uint32(line);
        uint32_t addr = addr_and_ptr.number;
        line = addr_and_ptr.endptr; // Move to the next character after the address

        if (we == 0) {
            // For read operations, the line should end after the address
            if (line[0] != 0xA && line[0] != 0xD && line[0] != '\0') {
                fprintf(stderr, "Error in file (3)\n");

                for (int j = 0; j < num_lines; j++) {
                    free(lines[j]);
                }
                free(lines);
                free(requests);

                exit(EXIT_FAILURE);
            }
        } else {
            // For write operations, check for the comma before the data
            if (line[0] != ',') {
                fprintf(stderr, "Error in file (4)\n");

                for (int j = 0; j < num_lines; j++) {
                    free(lines[j]);
                }
                free(lines);
                free(requests);

                exit(EXIT_FAILURE);
            }

            line++; // Move past the comma

            // Parse the data
            struct Uint32_and_endptr data_and_ptr = string_to_uint32(line);
            data = data_and_ptr.number;
            line = data_and_ptr.endptr; // Move to the next character after the data

            // The line should end after the data
            if (line[0] != 0xA && line[0] != 0xD && line[0] != '\0') {
                fprintf(stderr, "Error in file (5)\n");

                for (int j = 0; j < num_lines; j++) {
                    free(lines[j]);
                }
                free(lines);
                free(requests);

                exit(EXIT_FAILURE);
            }
        }

        // Populate the current request struct with the parsed values
        requests[i].addr = addr;
        requests[i].data = data;
        requests[i].we = we;

        // Reset line to NULL to ensure getline allocates new memory for the next line
        line = NULL;
    }

    return requests; // Return the array of Request structs
}

int main(int argc, char *argv[]) {
    int cycles = CYCLES_DEFAULT;
    bool directmapped = DIRECTMAPPED_DEFAULT;
    unsigned cacheline_size = CACHELINE_SIZE_DEFAULT;
    unsigned cachelines = CACHELINES_DEFAULT;
    unsigned cachelatancy = CACHELATENCY_DEFAULT;
    unsigned memorylatancy = MEMORYLATENCY_DEFAULT;
    char *tf = NULL;
    char *program_file_name = NULL;

    if (argc < 2) {
        fprintf(stderr, "you need to parse the file name that contains the program.\n");
        fprintf(stderr, "For more information use --help\n");
        return 0;
    }

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--directmapped") == 0) {
            directmapped = true;
        } else if (strcmp(argv[i], "--fullassociative") == 0) {
            directmapped = false;
        } else if (strcmp(argv[i], "--cacheline-size") == 0) {
            i++;
            if (i == argc || (atoi(argv[i]) == 2 || (!isPowerOf2_greater_1(atoi(argv[i]))))) {
                fprintf(stderr,"Cacheline size not provided or invalid\n");
                fprintf(stderr, "Cacheline size must be a power of 2 and at least 4\n");
                fprintf(stderr, "For more information use --help\n");
                return 0;
            }
            cacheline_size = atoi(argv[i]);
        } else if (strcmp(argv[i], "--cachelines") == 0) {
            i++;
            if (i == argc || (!isPowerOf2_greater_1(atoi(argv[i])))) {
                fprintf(stderr, "Cachelines not provided or invalid\n");
                fprintf(stderr, "Cachelines must be a power of 2 and at least 2\n");
                fprintf(stderr, "For more information use --help\n");
                return 0;
            }
            cachelines = atoi(argv[i]);
        } else if (strcmp(argv[i], "--cache-latency") == 0) {
            i++;
            if (i == argc || (atoi(argv[i]) == 0 && strcmp(argv[i], "0") != 0)) {
                fprintf(stderr, "Cache latency not provided or invalid\n");
                fprintf(stderr, "For more information use --help\n");
                return 0;
            }
            cachelatancy = atoi(argv[i]);
        } else if (strcmp(argv[i], "--memory-latency") == 0) {
            i++;
            if (i == argc || (atoi(argv[i]) == 0 && strcmp(argv[i], "0") != 0)) {
                fprintf(stderr, "Memory latency not provided or invalid\n");
                fprintf(stderr, "For more information use --help\n");
                return 0;
            }
            memorylatancy = atoi(argv[i]);
        } else if (strcmp(argv[i], "--cycles") == 0 || strcmp(argv[i], "-c") == 0) {
            i++;
            if (i == argc || (atoi(argv[i]) == 0 && strcmp(argv[i], "0") != 0)) {
                fprintf(stderr, "Cycles not provided or invalid\n");
                fprintf(stderr, "For more information use --help\n");
                return 0;
            }
            cycles = atoi(argv[i]);
        } else if (strncmp(argv[i], "--tf=", 5) == 0) {
            if (strlen(argv[i]) <= 5) {
                fprintf(stderr, "Output file not provided or invalid\n");
                fprintf(stderr, "For more information use --help\n");
                return 0;
            }
            tf = argv[i] + 5;
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Required arguments:\n programm file: the location of the file that contains all read and write "
                   "operations\n");
            printf("Options:\n");
            printf("-c <num> /--cycles <num>: number of cycles to be simulated  default: %i\n", CYCLES_DEFAULT);
            printf("--directmapped: simualtes a direct associative cache    default: %i\n", DIRECTMAPPED_DEFAULT);
            printf("--fullassociative: simualtes a full associative cache   default: %i\n", !DIRECTMAPPED_DEFAULT);
            printf("--cacheline-size <num>: number of cachelines    default: %i\n", CACHELINE_SIZE_DEFAULT);
            printf("--cache-latency <num>: latency of the cache in clock cycles. The latency is independent of hit or "
                   "miss and of read or write  default: %i\n",
                   CACHELATENCY_DEFAULT);
            printf("--memory-latency <num>: latency of the memory in clock cycles. The latency is independent of read "
                   "or write  default: %i\n",
                   MEMORYLATENCY_DEFAULT);
            printf("--tf=<file>: location of the file where the results of the program will be stored   default: no "
                   "output file will be written\n");
            return 0;
        } else if (strncmp(argv[i], "-", 1) == 0) {
            fprintf(stderr, "Option unknown: %s\n", argv[i]);
            fprintf(stderr, "For more information use --help\n");
            return 0;
        } else {
            if (program_file_name != NULL) {
                fprintf(stderr, "To many arguments given\n");
                fprintf(stderr, "For more information use --help\n");
                return 0;
            }
            program_file_name = argv[i];
        }
    }
    if (program_file_name == NULL) {
        fprintf(stderr, "you need to parse the file name that contains the program.\n");
        fprintf(stderr, "For more information use --help\n");
        return 0;
    }

    size_t numRequests = countlines(program_file_name);

    char **file_lines = read_file_lines(program_file_name, &numRequests);

    struct Request *requests = convert_lines_to_requests(file_lines, numRequests);

    printf("numRequests: %lu\n", numRequests);
    printf("cycles: %i \n", cycles);
    printf("directmapped: %i \n", directmapped);
    printf("cacheline_size: %i \n", cacheline_size);
    printf("cachelines: %i \n", cachelines);
    printf("cachelatancy: %i \n", cachelatancy);
    printf("memorylatancy: %i \n", memorylatancy);
    printf("tf: %s \n", tf);
    printf("program_file_name: %s \n", program_file_name);

    const struct Result result = run_simulation(cycles, directmapped, cachelines, cacheline_size, cachelatancy,
                                                memorylatancy, numRequests, requests, tf);

    double percentage = (double)result.hits / (double)numRequests * 100.0;

    printf("\n#### RESULT ####\n\n");
    printf("Cycles: %lu\n", result.cycles);
    printf("Hits: %lu\n", result.hits);
    printf("Misses: %lu\n", result.misses);
    printf("Percentage hits: %.2f%%\n", percentage);
    printf("Primitive Gate Count: %lu\n\n", result.primitiveGateCount);
    printf("################\n");

    fflush(stdout);

    for(int i = 0; i < numRequests; i++){
        free(file_lines[i]);
    }

    free(file_lines);

    free(requests);
    return 0;
}
