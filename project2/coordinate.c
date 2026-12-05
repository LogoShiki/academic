#include <stdio.h>
#include <stdlib.h>
#include "coordinate.h"

// reads one line from the input file
int read_coordinate(FILE *in, struct Coordinate *long1, struct Coordinate *lat1,
                    struct Coordinate *long2, struct Coordinate *lat2)
{
    return fscanf(in, "%3d%2d%2d%c %2d%2d%2d%c %3d%2d%2d%c %2d%2d%2d%c",
        &long1->degrees, &long1->minutes, &long1->seconds, &long1->direction,
        &lat1->degrees, &lat1->minutes, &lat1->seconds, &lat1->direction,
        &long2->degrees, &long2->minutes, &long2->seconds, &long2->direction,
        &lat2->degrees, &lat2->minutes, &lat2->seconds, &lat2->direction);
}

// changes a coordinate into total seconds
int to_seconds(struct Coordinate c)
{
    int total = c.degrees * 3600 + c.minutes * 60 + c.seconds;

    if (c.direction == 'W' || c.direction == 'S')
    {
        total = -total;
    }

    return total;
}

// calculates the taxicab distance between two points
int calc_distance(struct Coordinate long1, struct Coordinate lat1,
                  struct Coordinate long2, struct Coordinate lat2)
{
    int x1 = to_seconds(long1);
    int y1 = to_seconds(lat1);
    int x2 = to_seconds(long2);
    int y2 = to_seconds(lat2);

    return abs(x1 - x2) + abs(y1 - y2);
}

// prints one longitude and latitude pair
void print_coordinates(FILE *out, struct Coordinate longitude,
                       struct Coordinate latitude)
{
    fprintf(out, "(%03dd %02dm %02ds %c, %02dd %02dm %02ds %c)",
        longitude.degrees, longitude.minutes, longitude.seconds, longitude.direction,
        latitude.degrees, latitude.minutes, latitude.seconds, latitude.direction);
}

// prints the output header
void print_header(FILE *out)
{
    int i;

    fprintf(out, "First coordinate                  Second coordinate                 seconds     DMS\n");

    for (i = 0; i < 106; i++)
    {
        fprintf(out, "-");
    }

    fprintf(out, "\n");
}

// prints one full line of output
void print_record(FILE *out, struct Coordinate long1, struct Coordinate lat1,
                  struct Coordinate long2, struct Coordinate lat2, int distance)
{
    int degrees = distance / 3600;
    int minutes = (distance % 3600) / 60;
    int seconds = distance % 60;

    print_coordinates(out, long1, lat1);
    fprintf(out, "   ");
    print_coordinates(out, long2, lat2);

    fprintf(out, "%8d        %dd %02dm %02ds\n",
        distance, degrees, minutes, seconds);
}