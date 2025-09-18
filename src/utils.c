#include "../include/knapsack.h"

static int performance_stats_enabled = 0;
static clock_t total_solve_time = 0;
static int total_solutions = 0;

void knapsack_print_performance_stats(void) {
    if (!performance_stats_enabled) {
        printf("Performance statistics not enabled.\n");
        return;
    }

    if (total_solutions == 0) {
        printf("No solutions computed yet.\n");
        return;
    }

    double avg_time = ((double)total_solve_time / CLOCKS_PER_SEC) / total_solutions * 1000.0;

    printf("\n=== Performance Statistics ===\n");
    printf("Total solutions computed: %d\n", total_solutions);
    printf("Total solve time: %.3f ms\n", ((double)total_solve_time / CLOCKS_PER_SEC) * 1000.0);
    printf("Average solve time: %.3f ms\n", avg_time);
    printf("===============================\n");
}

KnapsackInstance* knapsack_load_from_file(const char* filename) {
    if (!filename) {
        return NULL;
    }

    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return NULL;
    }

    int num_items, capacity;
    if (fscanf(file, "%d %d", &num_items, &capacity) != 2) {
        printf("Error: Invalid file format\n");
        fclose(file);
        return NULL;
    }

    if (num_items <= 0 || capacity <= 0) {
        printf("Error: Invalid parameters - items: %d, capacity: %d\n", num_items, capacity);
        fclose(file);
        return NULL;
    }

    KnapsackInstance* instance = knapsack_instance_create(num_items, capacity);
    if (!instance) {
        printf("Error: Could not create knapsack instance\n");
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < num_items; i++) {
        int weight, value;
        if (fscanf(file, "%d %d", &weight, &value) != 2) {
            printf("Error: Could not read item %d\n", i + 1);
            knapsack_instance_destroy(instance);
            fclose(file);
            return NULL;
        }

        KnapsackError error = knapsack_instance_add_item(instance, weight, value);
        if (error != KNAPSACK_SUCCESS) {
            printf("Error: Could not add item %d (error code: %d)\n", i + 1, error);
            knapsack_instance_destroy(instance);
            fclose(file);
            return NULL;
        }
    }

    fclose(file);

    char instance_name[MAX_NAME_LEN];
    snprintf(instance_name, sizeof(instance_name), "Instance from %s", filename);
    strncpy(instance->name, instance_name, MAX_NAME_LEN - 1);
    instance->name[MAX_NAME_LEN - 1] = '\0';

    return instance;
}

void knapsack_save_solution_to_file(const KnapsackSolution* solution,
                                  const KnapsackInstance* instance,
                                  const char* filename) {
    if (!solution || !instance || !filename) {
        printf("Error: Invalid parameters for saving solution\n");
        return;
    }

    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not create file %s\n", filename);
        return;
    }

    fprintf(file, "=== Knapsack Solution ===\n");
    fprintf(file, "Instance: %s\n", instance->name);
    fprintf(file, "Algorithm: %s\n", solution->algorithm_name);
    fprintf(file, "Total Value: %d\n", solution->total_value);
    fprintf(file, "Total Weight: %d / %d\n", solution->total_weight, instance->capacity);
    fprintf(file, "Solve Time: %.3f ms\n", solution->solve_time);
    fprintf(file, "Optimal: %s\n", solution->is_optimal ? "Yes" : "Unknown");
    fprintf(file, "\n");

    fprintf(file, "Selected Items:\n");
    fprintf(file, "ID\tWeight\tValue\tRatio\n");
    fprintf(file, "--------------------------------\n");

    for (int i = 0; i < solution->num_items; i++) {
        if (solution->selected[i]) {
            fprintf(file, "%d\t%d\t%d\t%.2f\n",
                   instance->items[i].id,
                   instance->items[i].weight,
                   instance->items[i].value,
                   instance->items[i].ratio);
        }
    }

    fprintf(file, "--------------------------------\n");
    fprintf(file, "Solution validation: %s\n",
           knapsack_solution_is_valid(solution, instance) ? "PASSED" : "FAILED");

    fclose(file);
    printf("Solution saved to %s\n", filename);
}

void knapsack_print_instance_info(const KnapsackInstance* instance) {
    if (!instance) {
        printf("Error: NULL instance\n");
        return;
    }

    printf("\n=== Knapsack Instance Info ===\n");
    printf("Name: %s\n", instance->name);
    printf("Number of items: %d\n", instance->num_items);
    printf("Capacity: %d\n", instance->capacity);

    if (instance->num_items > 0) {
        int total_weight = 0;
        int total_value = 0;
        double min_ratio = instance->items[0].ratio;
        double max_ratio = instance->items[0].ratio;

        for (int i = 0; i < instance->num_items; i++) {
            total_weight += instance->items[i].weight;
            total_value += instance->items[i].value;

            if (instance->items[i].ratio < min_ratio) {
                min_ratio = instance->items[i].ratio;
            }
            if (instance->items[i].ratio > max_ratio) {
                max_ratio = instance->items[i].ratio;
            }
        }

        printf("Total weight of all items: %d\n", total_weight);
        printf("Total value of all items: %d\n", total_value);
        printf("Average weight per item: %.1f\n", (double)total_weight / instance->num_items);
        printf("Average value per item: %.1f\n", (double)total_value / instance->num_items);
        printf("Value/Weight ratio range: %.2f - %.2f\n", min_ratio, max_ratio);
        printf("Capacity utilization if all items: %.1f%%\n",
               (double)total_weight / instance->capacity * 100.0);
    }

    printf("==============================\n");
}

void knapsack_print_items_table(const KnapsackInstance* instance) {
    if (!instance || !instance->items) {
        printf("Error: Invalid instance\n");
        return;
    }

    printf("\n=== Items Table ===\n");
    printf("ID\tWeight\tValue\tRatio\n");
    printf("--------------------------------\n");

    for (int i = 0; i < instance->num_items; i++) {
        printf("%d\t%d\t%d\t%.2f\n",
               instance->items[i].id,
               instance->items[i].weight,
               instance->items[i].value,
               instance->items[i].ratio);
    }

    printf("--------------------------------\n");
}

int knapsack_compare_solutions(const KnapsackSolution* sol1,
                             const KnapsackSolution* sol2) {
    if (!sol1 || !sol2) {
        return 0;
    }

    if (sol1->total_value > sol2->total_value) {
        return 1;
    } else if (sol1->total_value < sol2->total_value) {
        return -1;
    } else {
        if (sol1->total_weight < sol2->total_weight) {
            return 1;
        } else if (sol1->total_weight > sol2->total_weight) {
            return -1;
        } else {
            return 0;
        }
    }
}

void knapsack_enable_performance_tracking(void) {
    performance_stats_enabled = 1;
    total_solve_time = 0;
    total_solutions = 0;
    printf("Performance tracking enabled.\n");
}

void knapsack_disable_performance_tracking(void) {
    performance_stats_enabled = 0;
    printf("Performance tracking disabled.\n");
}

KnapsackInstance* knapsack_generate_random_instance(int num_items, int capacity, int max_weight, int max_value) {
    if (num_items <= 0 || capacity <= 0 || max_weight <= 0 || max_value <= 0) {
        return NULL;
    }

    KnapsackInstance* instance = knapsack_instance_create(num_items, capacity);
    if (!instance) {
        return NULL;
    }

    srand((unsigned int)time(NULL));

    for (int i = 0; i < num_items; i++) {
        int weight = (rand() % max_weight) + 1;
        int value = (rand() % max_value) + 1;

        KnapsackError error = knapsack_instance_add_item(instance, weight, value);
        if (error != KNAPSACK_SUCCESS) {
            knapsack_instance_destroy(instance);
            return NULL;
        }
    }

    snprintf(instance->name, MAX_NAME_LEN, "Random Instance (%d items)", num_items);
    return instance;
}