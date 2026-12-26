/* Sensor monitor (simulated): reads CSV readings and prints a result for each. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define FIELDS 6

/* Returns 1 if text is a complete, finite number. */
static int parse_number(const char *s, double *out)
{
    char *end;
    if (*s == '\0') return 0;
    *out = strtod(s, &end);
    return *end == '\0' && isfinite(*out);
}

/* Interface: one CSV line in, "NORMAL", "ALERT" or "INVALID" out. */
static const char *check_reading(char *line, const char **id)
{
    char *f[FIELDS];
    int n = 0;
    char *p = line;
    double value, threshold;

    line[strcspn(line, "\r\n")] = '\0';
    for (;;) {                       /* split by hand so empty fields are kept */
        if (n == FIELDS) return "INVALID";
        f[n++] = p;
        p = strchr(p, ',');
        if (!p) break;
        *p++ = '\0';
    }
    *id = f[0];
    if (n != FIELDS) return "INVALID";
    for (int i = 0; i < FIELDS; i++)
        if (*f[i] == '\0') return "INVALID";
    if (strcmp(f[2], "voltage") && strcmp(f[2], "current") && strcmp(f[2], "temperature"))
        return "INVALID";
    if (!parse_number(f[3], &value) || !parse_number(f[4], &threshold))
        return "INVALID";
    return value > threshold ? "ALERT" : "NORMAL";
}

int main(int argc, char *argv[])
{
    char line[256];
    FILE *in;
    if (argc != 2 || !(in = fopen(argv[1], "r"))) {
        fprintf(stderr, "usage: %s input.csv\n", argv[0]);
        return 1;
    }
    if (!fgets(line, sizeof line, in)) {          /* header row */
        fprintf(stderr, "empty file\n");
        fclose(in);
        return 1;
    }
    puts("sample_id,result");
    while (fgets(line, sizeof line, in)) {
        const char *id = "";
        const char *result = check_reading(line, &id);
        printf("%s,%s\n", id, result);
    }
    fclose(in);
    return 0;
}
