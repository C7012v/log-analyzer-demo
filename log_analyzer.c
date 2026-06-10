#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024

typedef struct
{
    long total;
    long info;
    long warning;
    long error;
    long critical;
} LogStats;

void analyze_log(FILE *file, LogStats *stats)
{
    char line[MAX_LINE];

    while (fgets(line, sizeof(line), file))
    {
        stats->total++;

        if (strstr(line, "INFO"))
            stats->info++;

        if (strstr(line, "WARNING"))
            stats->warning++;

        if (strstr(line, "ERROR"))
            stats->error++;

        if (strstr(line, "CRITICAL"))
            stats->critical++;
    }
}

void print_report(const LogStats *stats)
{
    printf("\n===== LOG ANALYZER REPORT =====\n");
    printf("Total lines : %ld\n", stats->total);
    printf("INFO        : %ld\n", stats->info);
    printf("WARNING     : %ld\n", stats->warning);
    printf("ERROR       : %ld\n", stats->error);
    printf("CRITICAL    : %ld\n", stats->critical);
    printf("================================\n");
}

int main(int argc, char *argv[])
{
    FILE *file;
    LogStats stats = {0};

    if (argc != 2)
    {
        printf("Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    file = fopen(argv[1], "r");

    if (!file)
    {
        perror("Cannot open file");
        return EXIT_FAILURE;
    }

    analyze_log(file, &stats);

    fclose(file);

    print_report(&stats);

    return EXIT_SUCCESS;
}
