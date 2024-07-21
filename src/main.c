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

struct Uint32_and_endptr {
    uint32_t number;
    char *endptr;
};


#ifdef __cplusplus
extern "C" {
#endif

struct Result run_simulation(int cycles, int directMapped, unsigned cacheLines, unsigned cacheLineSize,
                             unsigned cacheLatency, unsigned memoryLatency, size_t numRequests,
                             struct Request *requests, const char *tracefile);

#ifdef __cplusplus
}
#endif


bool isPowerOf2(int n) {
    if (n < 2) {
        return false;
    }
    // A number is a power of 2 if it has exactly one bit set in its binary representation
    return (n & (n - 1)) == 0;
}

struct Uint32_and_endptr string_to_uint32_and_mov_str(const char *str) {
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

char **read_csv_lines(const char *filename, size_t *line_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return NULL;
    }

    size_t buffer_size = INITIAL_BUFFER_SIZE;
    size_t lines_capacity = 10;
    size_t lines_size = 0;

    char **lines = (char **)malloc(lines_capacity * sizeof(char *));
    if (!lines) {
        perror("Failed to allocate memory");
        fclose(file);
        return NULL;
    }

    char *buffer = (char *)malloc(buffer_size);
    if (!buffer) {
        perror("Failed to allocate buffer");
        fclose(file);
        free(lines);
        return NULL;
    }

    while (fgets(buffer, buffer_size, file)) {
        size_t len = strlen(buffer);

        // Reallocate buffer if the line is too long
        while (buffer[len - 1] != '\n' && !feof(file)) {
            buffer_size *= 2;
            buffer = (char *)realloc(buffer, buffer_size);
            if (!buffer) {
                perror("Failed to reallocate buffer");
                fclose(file);
                for (size_t i = 0; i < lines_size; i++) {
                    free(lines[i]);
                }
                free(lines);
                return NULL;
            }
            if (fgets(buffer + len, buffer_size - len, file)) {
                len += strlen(buffer + len);
            }
        }

        if (lines_size >= lines_capacity) {
            lines_capacity *= 2;
            lines = (char **)realloc(lines, lines_capacity * sizeof(char *));
            if (!lines) {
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

        lines[lines_size] = (char *)malloc((len + 1) * sizeof(char));
        if (!lines[lines_size]) {
            perror("Failed to allocate memory for line");
            fclose(file);
            free(buffer);
            for (size_t i = 0; i < lines_size; i++) {
                free(lines[i]);
            }
            free(lines);
            return NULL;
        }

        strcpy(lines[lines_size], buffer);
        lines_size++;
    }

    free(buffer);
    fclose(file);

    *line_count = lines_size;
    return lines;
}

struct Request *read_req_from_file(char **file, size_t lines) {

    struct Request *requests = (struct Request *)malloc(lines * sizeof(struct Request));

    if (!requests) {
        perror("Failed to allocate memory for requests");

        for (int i = 0; i < lines; i++) {
            free(file[i]);
        }
        free(file);

        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < lines; i++) {
        char *line = file[i];
        uint32_t data = 0;
        // Different line break chars: 0xA = LF, 0xD = CR
        if (line[0] == 0xA || line[0] == 0xD) {
            continue;
        }
        if (line[0] == '\0') {
            break;
        }

        int we;
        if (line[0] == 'W') {
            we = 1;
        } else if (line[0] == 'R') {
            we = 0;
        } else {
            fprintf(stderr, "Error in file (1)\n");

            for (int j = 0; j < lines; j++) {
                free(file[j]);
            }
            free(file);
            free(requests);

            exit(EXIT_FAILURE);
        }

        line++;
        if (line[0] != ',') {
            fprintf(stderr, "Error in file (2)\n");

            for (int j = 0; j < lines; j++) {
                free(file[j]);
            }
            free(file);
            free(requests);

            exit(EXIT_FAILURE);
        }

        line++;
        struct Uint32_and_endptr addr_and_ptr = string_to_uint32_and_mov_str(line);
        uint32_t addr = addr_and_ptr.number;
        line = addr_and_ptr.endptr;

        if (we == 0) {
            // Different line break chars: 0xA = LF, 0xD = CR
            if (line[0] != 0xA && line[0] != 0xD && line[0] != '\0') {
                fprintf(stderr, "Error in file (3)\n");

                for (int j = 0; j < lines; j++) {
                    free(file[j]);
                }
                free(file);
                free(requests);

                exit(EXIT_FAILURE);
            }
        } else {
            if (line[0] != ',') {
                fprintf(stderr, "Error in file (4)\n");

                for (int j = 0; j < lines; j++) {
                    free(file[j]);
                }
                free(file);
                free(requests);

                exit(EXIT_FAILURE);
            }
            line++;
            struct Uint32_and_endptr data_and_ptr = string_to_uint32_and_mov_str(line);
            data = data_and_ptr.number;
            line = data_and_ptr.endptr;

            // Different line break chars: 0xA = LF, 0xD = CR
            if (line[0] != 0xA && line[0] != 0xD && line[0] != '\0') {
                fprintf(stderr, "Error in file (5)\n");

                for (int j = 0; j < lines; j++) {
                    free(file[j]);
                }
                free(file);
                free(requests);

                exit(EXIT_FAILURE);
            }
        }
        requests[i].addr = addr;
        requests[i].data = data;
        requests[i].we = we;

        // Reset line to NULL to ensure getline allocates new memory for the next line
        line = NULL;
    }
    return requests;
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
            if (i == argc || (atoi(argv[i]) == 2 || (!isPowerOf2(atoi(argv[i]))))) {
                fprintf(stderr, "Cacheline size not provided or invalid\n");
                fprintf(stderr, "Cacheline size must be a power of 2 and at least 4\n");
                fprintf(stderr, "For more information use --help\n");
                return 0;
            }
            cacheline_size = atoi(argv[i]);
        } else if (strcmp(argv[i], "--cachelines") == 0) {
            i++;
            if (i == argc || (!isPowerOf2(atoi(argv[i])))) {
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

    char **file = read_csv_lines(program_file_name, &numRequests);

    struct Request *requests = read_req_from_file(file, numRequests);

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

    printf("\n#### RESULT ####\n\n");
    printf("Cycles: %lu\n", result.cycles);
    printf("Hits: %lu\n", result.hits);
    printf("Misses: %lu\n", result.misses);
    printf("Primitive Gate Count: %lu\n\n", result.primitiveGateCount);
    printf("################\n");

    fflush(stdout);

    for (int i = 0; i < numRequests; i++) {
        free(file[i]);
    }

    free(file);

    free(requests);
    return 0;
}
