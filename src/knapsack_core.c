#include "../include/knapsack.h"

KnapsackInstance* knapsack_instance_create(int max_items, int capacity) {
    if (max_items <= 0 || capacity <= 0) {
        return NULL;
    }

    KnapsackInstance* instance = (KnapsackInstance*)malloc(sizeof(KnapsackInstance));
    if (!instance) {
        return NULL;
    }

    instance->items = (Item*)malloc(sizeof(Item) * max_items);
    if (!instance->items) {
        free(instance);
        return NULL;
    }

    instance->num_items = 0;
    instance->capacity = capacity;
    instance->max_items = max_items;
    memset(instance->name, 0, MAX_NAME_LEN);
    strcpy(instance->name, "Knapsack Instance");

    return instance;
}

void knapsack_instance_destroy(KnapsackInstance* instance) {
    if (instance) {
        if (instance->items) {
            free(instance->items);
        }
        free(instance);
    }
}

KnapsackError knapsack_instance_add_item(KnapsackInstance* instance, int weight, int value) {
    if (!instance) {
        return KNAPSACK_ERROR_NULL_POINTER;
    }

    if (weight <= 0 || value <= 0) {
        return KNAPSACK_ERROR_INVALID_PARAMETER;
    }

    if (instance->num_items >= instance->max_items) {
        return KNAPSACK_ERROR_CAPACITY_EXCEEDED;
    }

    Item* item = &instance->items[instance->num_items];
    item->id = instance->num_items + 1;
    item->weight = weight;
    item->value = value;
    item->ratio = (double)value / weight;

    instance->num_items++;
    return KNAPSACK_SUCCESS;
}

void knapsack_instance_calculate_ratios(KnapsackInstance* instance) {
    if (!instance || !instance->items) {
        return;
    }

    for (int i = 0; i < instance->num_items; i++) {
        if (instance->items[i].weight > 0) {
            instance->items[i].ratio = (double)instance->items[i].value / instance->items[i].weight;
        } else {
            instance->items[i].ratio = 0.0;
        }
    }
}

KnapsackSolution* knapsack_solution_create(int num_items) {
    if (num_items <= 0) {
        return NULL;
    }

    KnapsackSolution* solution = (KnapsackSolution*)malloc(sizeof(KnapsackSolution));
    if (!solution) {
        return NULL;
    }

    solution->selected = (bool*)calloc(num_items, sizeof(bool));
    if (!solution->selected) {
        free(solution);
        return NULL;
    }

    solution->num_items = num_items;
    solution->total_value = 0;
    solution->total_weight = 0;
    solution->solve_time = 0.0;
    solution->is_optimal = false;
    memset(solution->algorithm_name, 0, MAX_NAME_LEN);

    return solution;
}

void knapsack_solution_destroy(KnapsackSolution* solution) {
    if (solution) {
        if (solution->selected) {
            free(solution->selected);
        }
        free(solution);
    }
}

bool knapsack_solution_is_valid(const KnapsackSolution* solution, const KnapsackInstance* instance) {
    if (!solution || !instance || !solution->selected || !instance->items) {
        return false;
    }

    if (solution->num_items != instance->num_items) {
        return false;
    }

    int total_weight = 0;
    int total_value = 0;

    for (int i = 0; i < solution->num_items; i++) {
        if (solution->selected[i]) {
            total_weight += instance->items[i].weight;
            total_value += instance->items[i].value;
        }
    }

    return (total_weight <= instance->capacity) &&
           (total_weight == solution->total_weight) &&
           (total_value == solution->total_value);
}

void knapsack_solution_calculate_totals(KnapsackSolution* solution, const KnapsackInstance* instance) {
    if (!solution || !instance || !solution->selected || !instance->items) {
        return;
    }

    solution->total_weight = 0;
    solution->total_value = 0;

    for (int i = 0; i < solution->num_items; i++) {
        if (solution->selected[i]) {
            solution->total_weight += instance->items[i].weight;
            solution->total_value += instance->items[i].value;
        }
    }
}

void knapsack_solution_print(const KnapsackSolution* solution, const KnapsackInstance* instance) {
    if (!solution || !instance) {
        printf("Invalid solution or instance\n");
        return;
    }

    printf("\n=== Knapsack Solution ===\n");
    printf("Algorithm: %s\n", solution->algorithm_name);
    printf("Total Value: %d\n", solution->total_value);
    printf("Total Weight: %d / %d\n", solution->total_weight, instance->capacity);
    printf("Solve Time: %.3f ms\n", solution->solve_time);
    printf("Optimal: %s\n", solution->is_optimal ? "Yes" : "Unknown");

    printf("\nSelected Items:\n");
    printf("ID\tWeight\tValue\tRatio\n");
    printf("--------------------------------\n");

    for (int i = 0; i < solution->num_items; i++) {
        if (solution->selected[i]) {
            printf("%d\t%d\t%d\t%.2f\n",
                   instance->items[i].id,
                   instance->items[i].weight,
                   instance->items[i].value,
                   instance->items[i].ratio);
        }
    }
    printf("--------------------------------\n");
}

double knapsack_get_time_ms(void) {
    clock_t time = clock();
    return ((double)time / CLOCKS_PER_SEC) * 1000.0;
}

static int compare_by_ratio_desc(const void* a, const void* b) {
    const Item* item_a = (const Item*)a;
    const Item* item_b = (const Item*)b;

    if (item_a->ratio > item_b->ratio) return -1;
    if (item_a->ratio < item_b->ratio) return 1;
    return 0;
}

static int compare_by_value_desc(const void* a, const void* b) {
    const Item* item_a = (const Item*)a;
    const Item* item_b = (const Item*)b;

    return item_b->value - item_a->value;
}

static int compare_by_weight_asc(const void* a, const void* b) {
    const Item* item_a = (const Item*)a;
    const Item* item_b = (const Item*)b;

    return item_a->weight - item_b->weight;
}

void knapsack_sort_items_by_ratio(KnapsackInstance* instance) {
    if (!instance || !instance->items) {
        return;
    }
    qsort(instance->items, instance->num_items, sizeof(Item), compare_by_ratio_desc);
}

void knapsack_sort_items_by_value(KnapsackInstance* instance) {
    if (!instance || !instance->items) {
        return;
    }
    qsort(instance->items, instance->num_items, sizeof(Item), compare_by_value_desc);
}

void knapsack_sort_items_by_weight(KnapsackInstance* instance) {
    if (!instance || !instance->items) {
        return;
    }
    qsort(instance->items, instance->num_items, sizeof(Item), compare_by_weight_asc);
}