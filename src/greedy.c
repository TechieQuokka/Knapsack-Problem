#include "../include/knapsack.h"

static KnapsackInstance* create_sorted_copy(const KnapsackInstance* instance, GreedyStrategy strategy) {
    KnapsackInstance* copy = knapsack_instance_create(instance->max_items, instance->capacity);
    if (!copy) {
        return NULL;
    }

    for (int i = 0; i < instance->num_items; i++) {
        copy->items[i] = instance->items[i];
    }
    copy->num_items = instance->num_items;

    switch (strategy) {
        case GREEDY_BY_RATIO:
            knapsack_sort_items_by_ratio(copy);
            break;
        case GREEDY_BY_VALUE:
            knapsack_sort_items_by_value(copy);
            break;
        case GREEDY_BY_WEIGHT:
            knapsack_sort_items_by_weight(copy);
            break;
        default:
            knapsack_sort_items_by_ratio(copy);
            break;
    }

    return copy;
}

static void map_solution_to_original(KnapsackSolution* solution,
                                   const KnapsackInstance* original,
                                   const KnapsackInstance* sorted) {
    if (!solution || !original || !sorted) {
        return;
    }

    bool* temp_selected = (bool*)calloc(original->num_items, sizeof(bool));
    if (!temp_selected) {
        return;
    }

    for (int sorted_idx = 0; sorted_idx < sorted->num_items; sorted_idx++) {
        if (solution->selected[sorted_idx]) {
            int original_id = sorted->items[sorted_idx].id;

            for (int orig_idx = 0; orig_idx < original->num_items; orig_idx++) {
                if (original->items[orig_idx].id == original_id) {
                    temp_selected[orig_idx] = true;
                    break;
                }
            }
        }
    }

    for (int i = 0; i < original->num_items; i++) {
        solution->selected[i] = temp_selected[i];
    }

    free(temp_selected);
}

KnapsackSolution* knapsack_solve_greedy(const KnapsackInstance* instance, GreedyStrategy strategy) {
    if (!instance || !instance->items || instance->num_items <= 0 || instance->capacity <= 0) {
        return NULL;
    }

    double start_time = knapsack_get_time_ms();

    KnapsackInstance* sorted_instance = create_sorted_copy(instance, strategy);
    if (!sorted_instance) {
        return NULL;
    }

    KnapsackSolution* solution = knapsack_solution_create(instance->num_items);
    if (!solution) {
        knapsack_instance_destroy(sorted_instance);
        return NULL;
    }

    int current_weight = 0;
    int current_value = 0;

    for (int i = 0; i < sorted_instance->num_items; i++) {
        int item_weight = sorted_instance->items[i].weight;
        int item_value = sorted_instance->items[i].value;

        if (current_weight + item_weight <= instance->capacity) {
            solution->selected[i] = true;
            current_weight += item_weight;
            current_value += item_value;
        }
    }

    map_solution_to_original(solution, instance, sorted_instance);
    knapsack_solution_calculate_totals(solution, instance);

    double end_time = knapsack_get_time_ms();
    solution->solve_time = end_time - start_time;
    solution->is_optimal = false;

    switch (strategy) {
        case GREEDY_BY_RATIO:
            strcpy(solution->algorithm_name, "Greedy (Ratio)");
            break;
        case GREEDY_BY_VALUE:
            strcpy(solution->algorithm_name, "Greedy (Value)");
            break;
        case GREEDY_BY_WEIGHT:
            strcpy(solution->algorithm_name, "Greedy (Weight)");
            break;
        default:
            strcpy(solution->algorithm_name, "Greedy");
            break;
    }

    knapsack_instance_destroy(sorted_instance);
    return solution;
}