#include "../include/knapsack.h"

typedef struct BBNode {
    int level;
    int current_weight;
    int current_value;
    double upper_bound;
    bool* selected;
    struct BBNode* next;
} BBNode;

typedef struct {
    BBNode* head;
    int size;
} PriorityQueue;

static BBNode* create_node(int level, int weight, int value, int num_items) {
    BBNode* node = (BBNode*)malloc(sizeof(BBNode));
    if (!node) {
        return NULL;
    }

    node->level = level;
    node->current_weight = weight;
    node->current_value = value;
    node->upper_bound = 0.0;
    node->next = NULL;

    node->selected = (bool*)calloc(num_items, sizeof(bool));
    if (!node->selected) {
        free(node);
        return NULL;
    }

    return node;
}

static void destroy_node(BBNode* node) {
    if (node) {
        if (node->selected) {
            free(node->selected);
        }
        free(node);
    }
}

static PriorityQueue* create_queue(void) {
    PriorityQueue* queue = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    if (!queue) {
        return NULL;
    }
    queue->head = NULL;
    queue->size = 0;
    return queue;
}

static void destroy_queue(PriorityQueue* queue) {
    if (!queue) {
        return;
    }

    BBNode* current = queue->head;
    while (current) {
        BBNode* next = current->next;
        destroy_node(current);
        current = next;
    }
    free(queue);
}

static void enqueue(PriorityQueue* queue, BBNode* node) {
    if (!queue || !node) {
        return;
    }

    if (!queue->head || node->upper_bound > queue->head->upper_bound) {
        node->next = queue->head;
        queue->head = node;
    } else {
        BBNode* current = queue->head;
        while (current->next && current->next->upper_bound >= node->upper_bound) {
            current = current->next;
        }
        node->next = current->next;
        current->next = node;
    }
    queue->size++;
}

static BBNode* dequeue(PriorityQueue* queue) {
    if (!queue || !queue->head) {
        return NULL;
    }

    BBNode* node = queue->head;
    queue->head = queue->head->next;
    queue->size--;
    return node;
}

static bool is_queue_empty(const PriorityQueue* queue) {
    return !queue || queue->head == NULL;
}

static double calculate_upper_bound(BBNode* node, const KnapsackInstance* instance) {
    if (node->current_weight >= instance->capacity) {
        return 0.0;
    }

    double bound = (double)node->current_value;
    int total_weight = node->current_weight;
    int level = node->level;

    KnapsackInstance* sorted_copy = knapsack_instance_create(instance->max_items, instance->capacity);
    if (!sorted_copy) {
        return bound;
    }

    for (int i = 0; i < instance->num_items; i++) {
        sorted_copy->items[i] = instance->items[i];
    }
    sorted_copy->num_items = instance->num_items;
    knapsack_sort_items_by_ratio(sorted_copy);

    for (int i = level; i < sorted_copy->num_items; i++) {
        if (total_weight + sorted_copy->items[i].weight <= instance->capacity) {
            total_weight += sorted_copy->items[i].weight;
            bound += sorted_copy->items[i].value;
        } else {
            double remaining_capacity = instance->capacity - total_weight;
            bound += (remaining_capacity / sorted_copy->items[i].weight) * sorted_copy->items[i].value;
            break;
        }
    }

    knapsack_instance_destroy(sorted_copy);
    return bound;
}

KnapsackSolution* knapsack_solve_branch_bound(const KnapsackInstance* instance) {
    if (!instance || !instance->items || instance->num_items <= 0 || instance->capacity <= 0) {
        return NULL;
    }

    double start_time = knapsack_get_time_ms();

    KnapsackInstance* sorted_instance = knapsack_instance_create(instance->max_items, instance->capacity);
    if (!sorted_instance) {
        return NULL;
    }

    for (int i = 0; i < instance->num_items; i++) {
        sorted_instance->items[i] = instance->items[i];
    }
    sorted_instance->num_items = instance->num_items;
    knapsack_sort_items_by_ratio(sorted_instance);

    PriorityQueue* queue = create_queue();
    if (!queue) {
        knapsack_instance_destroy(sorted_instance);
        return NULL;
    }

    KnapsackSolution* best_solution = knapsack_solution_create(instance->num_items);
    if (!best_solution) {
        destroy_queue(queue);
        knapsack_instance_destroy(sorted_instance);
        return NULL;
    }

    int best_value = 0;

    BBNode* root = create_node(-1, 0, 0, instance->num_items);
    if (!root) {
        knapsack_solution_destroy(best_solution);
        destroy_queue(queue);
        knapsack_instance_destroy(sorted_instance);
        return NULL;
    }

    root->upper_bound = calculate_upper_bound(root, sorted_instance);
    enqueue(queue, root);

    while (!is_queue_empty(queue)) {
        BBNode* current = dequeue(queue);
        if (!current) {
            break;
        }

        if (current->upper_bound <= best_value) {
            destroy_node(current);
            continue;
        }

        int level = current->level + 1;
        if (level >= sorted_instance->num_items) {
            if (current->current_value > best_value) {
                best_value = current->current_value;
                for (int i = 0; i < instance->num_items; i++) {
                    best_solution->selected[i] = current->selected[i];
                }
            }
            destroy_node(current);
            continue;
        }

        int item_weight = sorted_instance->items[level].weight;
        int item_value = sorted_instance->items[level].value;

        if (current->current_weight + item_weight <= sorted_instance->capacity) {
            BBNode* include_node = create_node(level,
                                             current->current_weight + item_weight,
                                             current->current_value + item_value,
                                             instance->num_items);
            if (include_node) {
                for (int i = 0; i < instance->num_items; i++) {
                    include_node->selected[i] = current->selected[i];
                }
                include_node->selected[level] = true;
                include_node->upper_bound = calculate_upper_bound(include_node, sorted_instance);

                if (include_node->upper_bound > best_value) {
                    enqueue(queue, include_node);
                } else {
                    destroy_node(include_node);
                }
            }
        }

        BBNode* exclude_node = create_node(level,
                                         current->current_weight,
                                         current->current_value,
                                         instance->num_items);
        if (exclude_node) {
            for (int i = 0; i < instance->num_items; i++) {
                exclude_node->selected[i] = current->selected[i];
            }
            exclude_node->upper_bound = calculate_upper_bound(exclude_node, sorted_instance);

            if (exclude_node->upper_bound > best_value) {
                enqueue(queue, exclude_node);
            } else {
                destroy_node(exclude_node);
            }
        }

        destroy_node(current);
    }

    for (int sorted_idx = 0; sorted_idx < sorted_instance->num_items; sorted_idx++) {
        if (best_solution->selected[sorted_idx]) {
            int original_id = sorted_instance->items[sorted_idx].id;
            best_solution->selected[sorted_idx] = false;

            for (int orig_idx = 0; orig_idx < instance->num_items; orig_idx++) {
                if (instance->items[orig_idx].id == original_id) {
                    best_solution->selected[orig_idx] = true;
                    break;
                }
            }
        }
    }

    knapsack_solution_calculate_totals(best_solution, instance);

    double end_time = knapsack_get_time_ms();
    best_solution->solve_time = end_time - start_time;
    best_solution->is_optimal = true;
    strcpy(best_solution->algorithm_name, "Branch & Bound");

    destroy_queue(queue);
    knapsack_instance_destroy(sorted_instance);

    return best_solution;
}