#include <stdio.h>
#include "coordinate.h"

// main function for the program
int main(int argc, char *argv[])
{
    FILE *input_file;
    FILE *output_file;

    struct Coordinate long1;
    struct Coordinate lat1;
    struct Coordinate long2;
    struct Coordinate lat2;

    int items_read;

    // checks if the input and output file names were given
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return 1;
    }

    // opens the input file
    input_file = fopen(argv[1], "r");

    if (input_file == NULL)
    {
        fprintf(stderr, "Could not open input file.\n");
        return 1;
    }

    // opens the output file
    output_file = fopen(argv[2], "w");

    if (output_file == NULL)
    {
        fprintf(stderr, "Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    // prints the header
    print_header(output_file);

    // reads and processes each line
    while ((items_read = read_coordinate(input_file, &long1, &lat1, &long2, &lat2)) == 16)
    {
        int distance;

        distance = calc_distance(long1, lat1, long2, lat2);

        print_record(output_file, long1, lat1, long2, lat2, distance);
    }

    // closes the files
    fclose(input_file);
    fclose(output_file);
    return 0;
}