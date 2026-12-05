#include <stdio.h>

struct Coordinate
{
    int degrees;
    int minutes;
    int seconds;
    char direction;
};

// reads coordinates from the file
int read_coordinate(FILE *in, struct Coordinate *long1, struct Coordinate *lat1,
                    struct Coordinate *long2, struct Coordinate *lat2);

// changes one coordinate into seconds
int to_seconds(struct Coordinate c);

// calculates the distance
int calc_distance(struct Coordinate long1, struct Coordinate lat1,
                  struct Coordinate long2, struct Coordinate lat2);

// prints one coordinate pair
void print_coordinates(FILE *out, struct Coordinate longitude,
                       struct Coordinate latitude);

// prints the table header
void print_header(FILE *out);

// prints one line of results
void print_record(FILE *out, struct Coordinate long1, struct Coordinate lat1,
                  struct Coordinate long2, struct Coordinate lat2, int distance);

#endif