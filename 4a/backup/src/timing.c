#include <stdlib.h>
#include "timing.h"
#include <stddef.h>
#include "struct_private.h"
#include "struct_public.h"
#include <time.h>

void timer_start(Timer *t) {
    gettimeofday(&t->start, NULL);
}

double timer_elapsed_ms(Timer *t) {
    struct timeval end;
    gettimeofday(&end, NULL);
    return (end.tv_sec - t->start.tv_sec) * 1000.0 + 
           (end.tv_usec - t->start.tv_usec) / 1000.0;
}

void choice(){
    printf("\n");
    printf("1) Timing for function add element \n");
    printf("2) Timing for function del element \n");
    printf("3) Timing for function search element \n");
    printf("4) Timing for function traversing the tree \n");
    printf("\n");
}

static unsigned generate_unique_key(BiTree* tree, unsigned key_range) {
    unsigned key;
    int attempts = 0;
    const int MAX = 1000;

    do {
        key = rand() % key_range;
        attempts++;
        if (attempts > MAX) {
            key_range *= 2;
            attempts = 0;
        }
    } while (search_to_key(tree, key, 0) != NULL);

    return key;
}

static unsigned* fill_tree_and_get_keys(BiTree* tree, int size, unsigned key_range) {
    unsigned* keys = (unsigned*)malloc(size * sizeof(unsigned));
    if (!keys) return NULL;

    for (int i = 0; i < size; i++) {
        unsigned info = rand();
        keys[i] = generate_unique_key(tree, key_range);
        add_el(tree, keys[i], &info);
    }

    return keys;
}

Err_Timing timing_add() {
    const int initial_sizes[] = {1000, 5000, 10000, 15000, 20000, 25000, 30000, 35000, 40000, 50000};
    const int num_sizes = sizeof(initial_sizes)/sizeof(initial_sizes[0]);
    const int num_repeats = 100;
    const int nodes_to_add = 100;
    const unsigned key_range = 10000000;

    FILE* file = fopen("add_timing.csv", "w");
    if (!file) return TIMING_UNLUCK;

    fprintf(file, "Size,Run,TotalTimeMs,AvgTimePerDelMs\n");
    srand(time(NULL));

    for (int i = 0; i < num_sizes; i++) {
        int size = initial_sizes[i];
        double total_avg_time = 0.0;

        for (int run = 0; run < num_repeats; run++) {
            BiTree* tree = create_BiTree();

            unsigned* initial_keys = fill_tree_and_get_keys(tree, size, key_range);
            if (!initial_keys) {
                free_BiTree(tree);
                continue;
            }

            unsigned keys[nodes_to_add];
            unsigned infos[nodes_to_add];
            for (int j = 0; j < nodes_to_add; j++) {
                keys[j] = generate_unique_key(tree, key_range);
                infos[j] = rand();
            }

            Timer t;
            timer_start(&t);
            for (int j = 0; j < nodes_to_add; j++) {
                add_el(tree, keys[j], &infos[j]);
            }
            double total_time = timer_elapsed_ms(&t);
            double avg_time = total_time / nodes_to_add;
            total_avg_time += avg_time;

            fprintf(file, "%d,%d,%.3f,%.6f\n", size, run+1, total_time, avg_time);

            if (initial_keys != NULL) {
                free(initial_keys);
                initial_keys = NULL;
            }
            if (tree != NULL) {
                free_BiTree(tree);
                tree = NULL;
            }

        }
        double overall_avg = total_avg_time / num_repeats;
        printf("\n>>> Size %5d: Average time to add_el = %.6f ms\n\n", size, overall_avg);

    }

    fclose(file);
    return TIMING_SUCCESS;
}

Err_Timing timing_del() {
    const int initial_sizes[] = {1000, 5000, 10000, 15000, 20000, 25000, 30000, 35000, 40000, 50000};
    const int num_sizes = sizeof(initial_sizes)/sizeof(initial_sizes[0]);
    const int num_repeats = 100;
    const int nodes_to_del = 100;
    const unsigned key_range = 10000000;

    FILE* file = fopen("del_timing.csv", "w");
    if (!file) return TIMING_UNLUCK;

    fprintf(file, "Size,Run,TotalTimeMs,AvgTimePerDelMs\n");
    srand(time(NULL));

    for (int i = 0; i < num_sizes; i++) {
        int size = initial_sizes[i];
        double total_avg_time = 0.0;

        for (int run = 0; run < num_repeats; run++) {
            BiTree* tree = create_BiTree();

            unsigned* all_keys = fill_tree_and_get_keys(tree, size, key_range);
            if (!all_keys) {
                free_BiTree(tree);
                continue;
            }

            unsigned keys_to_del[nodes_to_del];
            for (int j = 0; j < nodes_to_del; j++) {
                keys_to_del[j] = all_keys[rand() % size];
            }

            Timer t;
            timer_start(&t);
            for (int j = 0; j < nodes_to_del; j++) {
                del_el(tree, keys_to_del[j]);
            }
            double total_time = timer_elapsed_ms(&t);
            double avg_time = total_time / nodes_to_del;
            total_avg_time += avg_time;

            fprintf(file, "%d,%d,%.3f,%.6f\n", size, run+1, total_time, avg_time);

            free(all_keys);
            free_BiTree(tree);
        }

        double overall_avg = total_avg_time / num_repeats;
        printf("\n>>> Size %5d: Average time to del_el = %.6f ms\n\n", size, overall_avg);
    }

    fclose(file);
    return TIMING_SUCCESS;
}

Err_Timing timing_search() {
    const int initial_sizes[] = {1000, 5000, 10000, 15000, 20000, 25000, 30000, 35000, 40000, 50000};
    const int num_sizes = sizeof(initial_sizes)/sizeof(initial_sizes[0]);
    const int num_repeats = 100;
    const int searches_to_perform = 100;
    const unsigned key_range = 10000000;

    FILE* file = fopen("search_timing.csv", "w");
    if (!file) return TIMING_UNLUCK;

    fprintf(file, "Size,Run,TotalTimeMs,AvgTimePerSearchMs\n");
    srand(time(NULL));

    for (int i = 0; i < num_sizes; i++) {
        int size = initial_sizes[i];
        double total_avg_time = 0.0;

        for (int run = 0; run < num_repeats; run++) {
            BiTree* tree = create_BiTree();
            unsigned* keys = fill_tree_and_get_keys(tree, size, key_range);
            if (!keys) {
                free_BiTree(tree);
                continue;
            }

            unsigned search_keys[searches_to_perform];
            for (int j = 0; j < searches_to_perform; j++) {
                search_keys[j] = keys[rand() % size];
            }

            Timer t;
            timer_start(&t);
            for (int j = 0; j < searches_to_perform; j++) {
                search_to_key(tree, search_keys[j], 0);
            }
            double total_time = timer_elapsed_ms(&t);
            double avg_time = total_time / searches_to_perform;
            total_avg_time += avg_time;

            fprintf(file, "%d,%d,%.3f,%.6f\n", size, run+1, total_time, avg_time);

            free(keys);
            free_BiTree(tree);
        }

        double overall_avg = total_avg_time / num_repeats;
        printf("\n>>> Size %5d: Average time to search_key = %.6f ms\n\n", size, overall_avg);
    }

    fclose(file);
    return TIMING_SUCCESS;
}

Err_Timing timing_traverse() {
    const int tree_sizes[] = {1000, 5000, 10000, 15000, 20000, 25000, 30000, 35000, 40000, 50000};
    const int num_sizes = sizeof(tree_sizes)/sizeof(tree_sizes[0]);
    const int num_repeats = 100;
    const unsigned key_range = 10000000;

    FILE* file = fopen("traverse_timing.csv", "w");
    if (!file) return TIMING_UNLUCK;

    fprintf(file, "Size,Run,TimeMs\n");
    srand(time(NULL));

    for (int i = 0; i < num_sizes; i++) {
        int size = tree_sizes[i];
        double total_time_all_runs = 0.0;

        for (int run = 0; run < num_repeats; run++) {
            BiTree* tree = create_BiTree();
            unsigned* keys = fill_tree_and_get_keys(tree, size, key_range);
            if (!keys) {
                free_BiTree(tree);
                continue;
            }

            Timer t;
            timer_start(&t);
            traversing_BiTree(tree, 0, 0, 1);
            double time_ms = timer_elapsed_ms(&t);
            total_time_all_runs += time_ms;

            fprintf(file, "%d,%d,%.3f\n", size, run+1, time_ms);

            free(keys);
            free_BiTree(tree);
        }

        double overall_avg = total_time_all_runs / num_repeats;
        printf("\n>>> Size %5d: Average total traversal time = %.3f ms\n\n", size, overall_avg);
    }

    fclose(file);
    return TIMING_SUCCESS;
}
