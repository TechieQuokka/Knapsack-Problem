#ifndef KNAPSACK_H
#define KNAPSACK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ITEMS 1000
#define MAX_CAPACITY 10000
#define MAX_NAME_LEN 64

typedef struct {
    int id;
    int weight;
    int value;
    double ratio;
} Item;

typedef struct {
    Item* items;
    int num_items;
    int capacity;
    int max_items;
    char name[MAX_NAME_LEN];
} KnapsackInstance;

typedef struct {
    bool* selected;
    int num_items;
    int total_value;
    int total_weight;
    double solve_time;
    char algorithm_name[MAX_NAME_LEN];
    bool is_optimal;
} KnapsackSolution;

typedef enum {
    KNAPSACK_SUCCESS = 0,
    KNAPSACK_ERROR_NULL_POINTER,
    KNAPSACK_ERROR_INVALID_PARAMETER,
    KNAPSACK_ERROR_MEMORY_ALLOCATION,
    KNAPSACK_ERROR_CAPACITY_EXCEEDED
} KnapsackError;

typedef enum {
    GREEDY_BY_VALUE = 0,
    GREEDY_BY_WEIGHT,
    GREEDY_BY_RATIO
} GreedyStrategy;

KnapsackInstance* knapsack_instance_create(int max_items, int capacity);
void knapsack_instance_destroy(KnapsackInstance* instance);
KnapsackError knapsack_instance_add_item(KnapsackInstance* instance, int weight, int value);
void knapsack_instance_calculate_ratios(KnapsackInstance* instance);

KnapsackSolution* knapsack_solution_create(int num_items);
void knapsack_solution_destroy(KnapsackSolution* solution);
bool knapsack_solution_is_valid(const KnapsackSolution* solution, const KnapsackInstance* instance);
void knapsack_solution_calculate_totals(KnapsackSolution* solution, const KnapsackInstance* instance);
void knapsack_solution_print(const KnapsackSolution* solution, const KnapsackInstance* instance);

KnapsackSolution* knapsack_solve_dp(const KnapsackInstance* instance);
KnapsackSolution* knapsack_solve_dp_optimized(const KnapsackInstance* instance);
KnapsackSolution* knapsack_solve_greedy(const KnapsackInstance* instance, GreedyStrategy strategy);
KnapsackSolution* knapsack_solve_branch_bound(const KnapsackInstance* instance);

void knapsack_sort_items_by_ratio(KnapsackInstance* instance);
void knapsack_sort_items_by_value(KnapsackInstance* instance);
void knapsack_sort_items_by_weight(KnapsackInstance* instance);

double knapsack_get_time_ms(void);
void knapsack_print_performance_stats(void);

KnapsackInstance* knapsack_load_from_file(const char* filename);
void knapsack_save_solution_to_file(const KnapsackSolution* solution, const KnapsackInstance* instance, const char* filename);

void knapsack_print_instance_info(const KnapsackInstance* instance);
void knapsack_print_items_table(const KnapsackInstance* instance);
int knapsack_compare_solutions(const KnapsackSolution* sol1, const KnapsackSolution* sol2);
void knapsack_enable_performance_tracking(void);
void knapsack_disable_performance_tracking(void);
KnapsackInstance* knapsack_generate_random_instance(int num_items, int capacity, int max_weight, int max_value);

#endif