# Knapsack Problem C언어 구현 아키텍처 설계서

## 개요

이 문서는 배낭 문제(Knapsack Problem)를 C언어로 효율적이고 확장 가능하게 구현하기 위한 시스템 아키텍처를 정의합니다. 모듈러 설계 원칙을 기반으로 하여 다양한 알고리즘을 플러그인 형태로 교체할 수 있으며, 성능 최적화와 유지보수성을 동시에 고려한 구조를 제안합니다.

## 아키텍처 원칙

### 1. 모듈성 (Modularity)
- 각 알고리즘을 독립적인 모듈로 구현
- 공통 인터페이스를 통한 알고리즘 교체 가능
- 의존성 최소화를 통한 결합도 감소

### 2. 확장성 (Scalability)
- 새로운 알고리즘 추가 용이성
- 다양한 변형 문제 지원 가능
- 병렬 처리 및 분산 처리 지원

### 3. 성능 최적화 (Performance)
- 메모리 효율적인 자료구조 사용
- 캐시 친화적인 메모리 접근 패턴
- SIMD 및 병렬 처리 활용

### 4. 유지보수성 (Maintainability)
- 명확한 코드 구조와 네이밍 규칙
- 포괄적인 테스트 커버리지
- 상세한 문서화

## 전체 시스템 구조

```
knapsack-system/
├── include/                 # 헤더 파일
│   ├── core/               # 핵심 인터페이스
│   ├── algorithms/         # 알고리즘별 헤더
│   ├── data_structures/    # 자료구조 정의
│   └── utils/              # 유틸리티 함수
├── src/                    # 구현 파일
│   ├── core/               # 핵심 구현
│   ├── algorithms/         # 알고리즘 구현
│   ├── data_structures/    # 자료구조 구현
│   └── utils/              # 유틸리티 구현
├── tests/                  # 테스트 코드
│   ├── unit/               # 단위 테스트
│   ├── integration/        # 통합 테스트
│   └── performance/        # 성능 테스트
├── examples/               # 사용 예제
├── benchmarks/             # 벤치마크 도구
├── docs/                   # 문서
└── build/                  # 빌드 시스템
```

## 핵심 컴포넌트 설계

### 1. 데이터 구조 계층 (Data Structure Layer)

#### 1.1 기본 데이터 타입

```c
// include/data_structures/basic_types.h
#ifndef KNAPSACK_BASIC_TYPES_H
#define KNAPSACK_BASIC_TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// 기본 정수 타입 정의
typedef int32_t weight_t;
typedef int32_t value_t;
typedef uint32_t item_id_t;
typedef double ratio_t;

// 에러 코드 정의
typedef enum {
    KNAPSACK_SUCCESS = 0,
    KNAPSACK_ERROR_NULL_POINTER,
    KNAPSACK_ERROR_INVALID_PARAMETER,
    KNAPSACK_ERROR_MEMORY_ALLOCATION,
    KNAPSACK_ERROR_CAPACITY_EXCEEDED,
    KNAPSACK_ERROR_ALGORITHM_FAILED
} knapsack_error_t;

#endif
```

#### 1.2 물건(Item) 구조체

```c
// include/data_structures/item.h
#ifndef KNAPSACK_ITEM_H
#define KNAPSACK_ITEM_H

#include "basic_types.h"

// 물건 정보 구조체
typedef struct {
    item_id_t id;           // 고유 식별자
    weight_t weight;        // 무게
    value_t value;          // 가치
    ratio_t ratio;          // 가치/무게 비율 (캐시용)
    void* user_data;        // 사용자 정의 데이터
} knapsack_item_t;

// 물건 비교 함수 타입
typedef int (*item_compare_fn_t)(const knapsack_item_t* a, const knapsack_item_t* b);

// 물건 관련 함수
knapsack_item_t* item_create(item_id_t id, weight_t weight, value_t value);
void item_destroy(knapsack_item_t* item);
void item_calculate_ratio(knapsack_item_t* item);
int item_compare_by_ratio_desc(const knapsack_item_t* a, const knapsack_item_t* b);
int item_compare_by_value_desc(const knapsack_item_t* a, const knapsack_item_t* b);
int item_compare_by_weight_asc(const knapsack_item_t* a, const knapsack_item_t* b);

#endif
```

#### 1.3 문제 인스턴스 구조체

```c
// include/data_structures/instance.h
#ifndef KNAPSACK_INSTANCE_H
#define KNAPSACK_INSTANCE_H

#include "item.h"

// 배낭 문제 인스턴스
typedef struct {
    knapsack_item_t* items;     // 물건 배열
    size_t num_items;           // 물건 개수
    size_t capacity_items;      // 물건 배열 용량
    weight_t capacity;          // 배낭 용량
    char* name;                 // 인스턴스 이름
    void* metadata;             // 메타데이터
} knapsack_instance_t;

// 인스턴스 관련 함수
knapsack_instance_t* instance_create(size_t initial_capacity, weight_t knapsack_capacity);
void instance_destroy(knapsack_instance_t* instance);
knapsack_error_t instance_add_item(knapsack_instance_t* instance, const knapsack_item_t* item);
knapsack_error_t instance_remove_item(knapsack_instance_t* instance, item_id_t id);
knapsack_error_t instance_sort_items(knapsack_instance_t* instance, item_compare_fn_t compare_fn);
bool instance_validate(const knapsack_instance_t* instance);

#endif
```

#### 1.4 해(Solution) 구조체

```c
// include/data_structures/solution.h
#ifndef KNAPSACK_SOLUTION_H
#define KNAPSACK_SOLUTION_H

#include "instance.h"
#include <time.h>

// 해 정보 구조체
typedef struct {
    bool* selected;             // 선택 여부 배열
    size_t num_items;           // 물건 개수
    value_t total_value;        // 총 가치
    weight_t total_weight;      // 총 무게
    double solve_time;          // 해결 시간 (초)
    char algorithm_name[64];    // 사용된 알고리즘 이름
    bool is_optimal;            // 최적해 여부
    void* algorithm_data;       // 알고리즘별 추가 데이터
} knapsack_solution_t;

// 해 관련 함수
knapsack_solution_t* solution_create(size_t num_items);
void solution_destroy(knapsack_solution_t* solution);
knapsack_error_t solution_select_item(knapsack_solution_t* solution, size_t index);
knapsack_error_t solution_deselect_item(knapsack_solution_t* solution, size_t index);
bool solution_is_valid(const knapsack_solution_t* solution, const knapsack_instance_t* instance);
void solution_calculate_totals(knapsack_solution_t* solution, const knapsack_instance_t* instance);
void solution_print(const knapsack_solution_t* solution, const knapsack_instance_t* instance);

#endif
```

### 2. 알고리즘 인터페이스 계층 (Algorithm Interface Layer)

#### 2.1 공통 알고리즘 인터페이스

```c
// include/core/algorithm_interface.h
#ifndef KNAPSACK_ALGORITHM_INTERFACE_H
#define KNAPSACK_ALGORITHM_INTERFACE_H

#include "data_structures/solution.h"

// 알고리즘 메타데이터
typedef struct {
    const char* name;               // 알고리즘 이름
    const char* description;        // 설명
    const char* time_complexity;    // 시간 복잡도
    const char* space_complexity;   // 공간 복잡도
    bool guarantees_optimal;        // 최적해 보장 여부
    size_t max_items;              // 최대 처리 가능 물건 수
    weight_t max_capacity;         // 최대 처리 가능 용량
} algorithm_info_t;

// 알고리즘 설정
typedef struct {
    bool enable_parallelization;    // 병렬 처리 활성화
    int num_threads;               // 스레드 수
    size_t memory_limit;           // 메모리 제한 (bytes)
    double time_limit;             // 시간 제한 (초)
    void* custom_params;           // 알고리즘별 커스텀 파라미터
} algorithm_config_t;

// 알고리즘 함수 포인터 타입
typedef knapsack_solution_t* (*solve_function_t)(
    const knapsack_instance_t* instance,
    const algorithm_config_t* config
);

// 알고리즘 구조체
typedef struct {
    algorithm_info_t info;
    solve_function_t solve;
    void (*cleanup)(void* algorithm_data);
} knapsack_algorithm_t;

// 알고리즘 팩토리 함수
typedef knapsack_algorithm_t* (*algorithm_factory_t)(void);

#endif
```

#### 2.2 알고리즘 레지스트리

```c
// include/core/algorithm_registry.h
#ifndef KNAPSACK_ALGORITHM_REGISTRY_H
#define KNAPSACK_ALGORITHM_REGISTRY_H

#include "algorithm_interface.h"

// 알고리즘 레지스트리 엔트리
typedef struct {
    char name[64];
    algorithm_factory_t factory;
    bool is_active;
} registry_entry_t;

// 레지스트리 관련 함수
knapsack_error_t registry_init(void);
void registry_cleanup(void);
knapsack_error_t registry_register_algorithm(const char* name, algorithm_factory_t factory);
knapsack_error_t registry_unregister_algorithm(const char* name);
knapsack_algorithm_t* registry_create_algorithm(const char* name);
const char** registry_list_algorithms(size_t* count);

#endif
```

### 3. 구체적 알고리즘 구현

#### 3.1 동적 계획법 (Dynamic Programming)

```c
// include/algorithms/dynamic_programming.h
#ifndef KNAPSACK_DP_H
#define KNAPSACK_DP_H

#include "core/algorithm_interface.h"

// DP 알고리즘 설정
typedef struct {
    bool space_optimized;       // 공간 최적화 활성화
    bool track_solution;        // 해 추적 활성화
    bool use_bitwise;          // 비트 연산 활용
} dp_config_t;

// DP 테이블 구조체
typedef struct {
    value_t** table;           // 2D DP 테이블
    size_t rows;               // 행 수 (물건 수 + 1)
    size_t cols;               // 열 수 (용량 + 1)
    bool space_optimized;      // 공간 최적화 여부
} dp_table_t;

// DP 관련 함수
knapsack_algorithm_t* dp_create_algorithm(void);
knapsack_solution_t* dp_solve(const knapsack_instance_t* instance, const algorithm_config_t* config);
knapsack_solution_t* dp_solve_optimized(const knapsack_instance_t* instance, const algorithm_config_t* config);
dp_table_t* dp_table_create(size_t num_items, weight_t capacity, bool space_optimized);
void dp_table_destroy(dp_table_t* table);
void dp_reconstruct_solution(const dp_table_t* table, const knapsack_instance_t* instance, knapsack_solution_t* solution);

#endif
```

#### 3.2 탐욕 알고리즘 (Greedy Algorithm)

```c
// include/algorithms/greedy.h
#ifndef KNAPSACK_GREEDY_H
#define KNAPSACK_GREEDY_H

#include "core/algorithm_interface.h"

// 탐욕 알고리즘 전략
typedef enum {
    GREEDY_BY_VALUE,           // 가치 순
    GREEDY_BY_WEIGHT,          // 무게 순 (오름차순)
    GREEDY_BY_RATIO,           // 가치/무게 비율 순
    GREEDY_BY_DENSITY          // 가치 밀도 순
} greedy_strategy_t;

// 탐욕 알고리즘 설정
typedef struct {
    greedy_strategy_t strategy;     // 선택 전략
    bool allow_fractional;          // 부분 배낭 허용 여부
    bool use_lookahead;            // 선행 검색 사용
} greedy_config_t;

// 탐욕 알고리즘 함수
knapsack_algorithm_t* greedy_create_algorithm(void);
knapsack_solution_t* greedy_solve(const knapsack_instance_t* instance, const algorithm_config_t* config);
knapsack_solution_t* greedy_solve_fractional(const knapsack_instance_t* instance, const algorithm_config_t* config);
void greedy_sort_items(knapsack_instance_t* instance, greedy_strategy_t strategy);

#endif
```

#### 3.3 분기 한정법 (Branch and Bound)

```c
// include/algorithms/branch_bound.h
#ifndef KNAPSACK_BRANCH_BOUND_H
#define KNAPSACK_BRANCH_BOUND_H

#include "core/algorithm_interface.h"
#include "data_structures/priority_queue.h"

// 분기 한정 노드
typedef struct bb_node {
    int level;                      // 현재 레벨 (물건 인덱스)
    weight_t current_weight;        // 현재 무게
    value_t current_value;          // 현재 가치
    value_t upper_bound;            // 상한값
    uint64_t selected_mask;         // 선택된 물건 비트마스크
    struct bb_node* parent;         // 부모 노드
} bb_node_t;

// 분기 한정 설정
typedef struct {
    bool use_best_first;            // 최적 우선 탐색 사용
    bool use_depth_first;           // 깊이 우선 탐색 사용
    bool enable_pruning;            // 가지치기 활성화
    double bound_tolerance;         // 상한값 허용 오차
    size_t max_nodes;              // 최대 노드 수
} bb_config_t;

// 분기 한정 관련 함수
knapsack_algorithm_t* bb_create_algorithm(void);
knapsack_solution_t* bb_solve(const knapsack_instance_t* instance, const algorithm_config_t* config);
bb_node_t* bb_node_create(int level, weight_t weight, value_t value);
void bb_node_destroy(bb_node_t* node);
value_t bb_calculate_upper_bound(const bb_node_t* node, const knapsack_instance_t* instance);
bool bb_should_prune(const bb_node_t* node, value_t best_value);

#endif
```

### 4. 유틸리티 계층 (Utility Layer)

#### 4.1 메모리 관리

```c
// include/utils/memory_manager.h
#ifndef KNAPSACK_MEMORY_MANAGER_H
#define KNAPSACK_MEMORY_MANAGER_H

#include <stddef.h>

// 메모리 풀 구조체
typedef struct {
    void* pool;                 // 메모리 풀
    size_t pool_size;           // 풀 크기
    size_t allocated;           // 할당된 크기
    size_t alignment;           // 정렬 크기
    bool is_growable;           // 확장 가능 여부
} memory_pool_t;

// 메모리 통계
typedef struct {
    size_t total_allocated;     // 총 할당량
    size_t current_usage;       // 현재 사용량
    size_t peak_usage;          // 최대 사용량
    size_t allocation_count;    // 할당 횟수
    size_t deallocation_count;  // 해제 횟수
} memory_stats_t;

// 메모리 관리 함수
memory_pool_t* memory_pool_create(size_t size, size_t alignment);
void memory_pool_destroy(memory_pool_t* pool);
void* memory_pool_allocate(memory_pool_t* pool, size_t size);
void memory_pool_reset(memory_pool_t* pool);
memory_stats_t memory_get_stats(void);
void memory_print_stats(void);

#endif
```

#### 4.2 성능 측정

```c
// include/utils/performance.h
#ifndef KNAPSACK_PERFORMANCE_H
#define KNAPSACK_PERFORMANCE_H

#include <time.h>
#include <stdint.h>

// 성능 카운터
typedef struct {
    struct timespec start_time;     // 시작 시간
    struct timespec end_time;       // 종료 시간
    clock_t cpu_start;             // CPU 시작 시간
    clock_t cpu_end;               // CPU 종료 시간
    uint64_t instructions;         // 실행된 명령어 수
    uint64_t cache_misses;         // 캐시 미스 수
} performance_counter_t;

// 성능 측정 함수
performance_counter_t* perf_counter_create(void);
void perf_counter_destroy(performance_counter_t* counter);
void perf_counter_start(performance_counter_t* counter);
void perf_counter_stop(performance_counter_t* counter);
double perf_get_wall_time(const performance_counter_t* counter);
double perf_get_cpu_time(const performance_counter_t* counter);
void perf_print_results(const performance_counter_t* counter);

#endif
```

#### 4.3 로깅 시스템

```c
// include/utils/logger.h
#ifndef KNAPSACK_LOGGER_H
#define KNAPSACK_LOGGER_H

#include <stdio.h>

// 로그 레벨
typedef enum {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_CRITICAL
} log_level_t;

// 로그 설정
typedef struct {
    log_level_t min_level;      // 최소 로그 레벨
    FILE* output_file;          // 출력 파일
    bool enable_timestamp;      // 타임스탬프 활성화
    bool enable_colors;         // 색상 활성화
    bool enable_thread_id;      // 스레드 ID 활성화
} log_config_t;

// 로깅 함수
void log_init(const log_config_t* config);
void log_cleanup(void);
void log_debug(const char* format, ...);
void log_info(const char* format, ...);
void log_warning(const char* format, ...);
void log_error(const char* format, ...);
void log_critical(const char* format, ...);

// 매크로 정의
#define LOG_DEBUG(...) log_debug(__VA_ARGS__)
#define LOG_INFO(...) log_info(__VA_ARGS__)
#define LOG_WARNING(...) log_warning(__VA_ARGS__)
#define LOG_ERROR(...) log_error(__VA_ARGS__)
#define LOG_CRITICAL(...) log_critical(__VA_ARGS__)

#endif
```

### 5. 테스트 프레임워크

#### 5.1 단위 테스트 프레임워크

```c
// include/testing/unit_test.h
#ifndef KNAPSACK_UNIT_TEST_H
#define KNAPSACK_UNIT_TEST_H

#include <stdbool.h>

// 테스트 결과 구조체
typedef struct {
    int total_tests;            // 총 테스트 수
    int passed_tests;           // 통과한 테스트 수
    int failed_tests;           // 실패한 테스트 수
    double total_time;          // 총 소요 시간
} test_results_t;

// 테스트 함수 타입
typedef bool (*test_function_t)(void);

// 테스트 케이스 구조체
typedef struct {
    const char* name;           // 테스트 이름
    test_function_t function;   // 테스트 함수
    bool enabled;               // 활성화 여부
} test_case_t;

// 테스트 스위트 구조체
typedef struct {
    const char* name;           // 스위트 이름
    test_case_t* tests;         // 테스트 케이스 배열
    size_t num_tests;           // 테스트 수
    void (*setup)(void);        // 설정 함수
    void (*teardown)(void);     // 정리 함수
} test_suite_t;

// 테스트 매크로
#define ASSERT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            printf("ASSERTION FAILED: %s at %s:%d\n", #condition, __FILE__, __LINE__); \
            return false; \
        } \
    } while(0)

#define ASSERT_FALSE(condition) ASSERT_TRUE(!(condition))
#define ASSERT_EQUAL(expected, actual) ASSERT_TRUE((expected) == (actual))
#define ASSERT_NOT_EQUAL(expected, actual) ASSERT_TRUE((expected) != (actual))
#define ASSERT_NULL(ptr) ASSERT_TRUE((ptr) == NULL)
#define ASSERT_NOT_NULL(ptr) ASSERT_TRUE((ptr) != NULL)

// 테스트 함수
test_results_t run_test_suite(const test_suite_t* suite);
void print_test_results(const test_results_t* results);

#endif
```

#### 5.2 벤치마크 프레임워크

```c
// include/testing/benchmark.h
#ifndef KNAPSACK_BENCHMARK_H
#define KNAPSACK_BENCHMARK_H

#include "core/algorithm_interface.h"
#include "utils/performance.h"

// 벤치마크 설정
typedef struct {
    size_t num_runs;            // 실행 횟수
    bool warm_up;               // 워밍업 실행 여부
    size_t warm_up_runs;        // 워밍업 실행 횟수
    bool randomize_order;       // 실행 순서 랜덤화
    double timeout;             // 타임아웃 (초)
} benchmark_config_t;

// 벤치마크 결과
typedef struct {
    const char* algorithm_name; // 알고리즘 이름
    double min_time;            // 최소 시간
    double max_time;            // 최대 시간
    double avg_time;            // 평균 시간
    double std_dev;             // 표준편차
    size_t memory_usage;        // 메모리 사용량
    bool is_optimal;            // 최적해 여부
    value_t solution_value;     // 해의 가치
} benchmark_result_t;

// 벤치마크 함수
benchmark_result_t* benchmark_algorithm(
    const knapsack_algorithm_t* algorithm,
    const knapsack_instance_t* instance,
    const benchmark_config_t* config
);

void benchmark_compare_algorithms(
    const knapsack_algorithm_t** algorithms,
    size_t num_algorithms,
    const knapsack_instance_t* instance,
    const benchmark_config_t* config
);

void benchmark_print_results(const benchmark_result_t* results, size_t count);

#endif
```

## 빌드 시스템 및 배포

### 1. CMake 빌드 설정

```cmake
# CMakeLists.txt
cmake_minimum_required(VERSION 3.12)
project(knapsack_solver VERSION 1.0.0 LANGUAGES C)

# C 표준 설정
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 컴파일러 플래그
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall -Wextra -Wpedantic -Wshadow -Wstrict-aliasing")
set(CMAKE_C_FLAGS_RELEASE "-O3 -DNDEBUG -march=native")

# 옵션 설정
option(ENABLE_OPENMP "Enable OpenMP support" ON)
option(ENABLE_SIMD "Enable SIMD optimizations" ON)
option(ENABLE_TESTING "Enable testing" ON)
option(ENABLE_BENCHMARKS "Enable benchmarks" ON)

# 소스 파일 설정
file(GLOB_RECURSE SOURCES "src/*.c")
file(GLOB_RECURSE HEADERS "include/*.h")

# 라이브러리 생성
add_library(knapsack_static STATIC ${SOURCES})
add_library(knapsack_shared SHARED ${SOURCES})

# 헤더 파일 경로
target_include_directories(knapsack_static PUBLIC include)
target_include_directories(knapsack_shared PUBLIC include)

# OpenMP 지원
if(ENABLE_OPENMP)
    find_package(OpenMP REQUIRED)
    target_link_libraries(knapsack_static OpenMP::OpenMP_C)
    target_link_libraries(knapsack_shared OpenMP::OpenMP_C)
endif()

# 테스트 설정
if(ENABLE_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()

# 벤치마크 설정
if(ENABLE_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
```

### 2. Makefile 설정

```makefile
# Makefile
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O3 -march=native
LDFLAGS = -lm -lpthread

SRCDIR = src
INCDIR = include
TESTDIR = tests
BUILDDIR = build
OBJDIR = $(BUILDDIR)/obj

SOURCES = $(shell find $(SRCDIR) -name "*.c")
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
TARGET = $(BUILDDIR)/libknapsack.a

.PHONY: all clean test benchmark install

all: $(TARGET)

$(TARGET): $(OBJECTS) | $(BUILDDIR)
	$(AR) rcs $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(OBJDIR):
	mkdir -p $(OBJDIR)

test: $(TARGET)
	$(MAKE) -C $(TESTDIR)
	./$(TESTDIR)/run_tests

benchmark: $(TARGET)
	$(MAKE) -C benchmarks
	./benchmarks/run_benchmarks

clean:
	rm -rf $(BUILDDIR)
	$(MAKE) -C $(TESTDIR) clean
	$(MAKE) -C benchmarks clean

install: $(TARGET)
	cp $(TARGET) /usr/local/lib/
	cp -r $(INCDIR)/* /usr/local/include/
```

## 사용 예제

### 1. 기본 사용법

```c
// examples/basic_usage.c
#include <stdio.h>
#include <stdlib.h>
#include "knapsack.h"

int main() {
    // 1. 문제 인스턴스 생성
    knapsack_instance_t* instance = instance_create(10, 50);

    // 2. 물건 추가
    knapsack_item_t items[] = {
        {1, 20, 60},   // id=1, weight=20, value=60
        {2, 30, 100},  // id=2, weight=30, value=100
        {3, 10, 40},   // id=3, weight=10, value=40
        {4, 40, 120},  // id=4, weight=40, value=120
        {5, 25, 80}    // id=5, weight=25, value=80
    };

    for (int i = 0; i < 5; i++) {
        instance_add_item(instance, &items[i]);
    }

    // 3. 알고리즘 생성 및 실행
    knapsack_algorithm_t* dp_algo = registry_create_algorithm("dynamic_programming");

    algorithm_config_t config = {
        .enable_parallelization = false,
        .num_threads = 1,
        .memory_limit = 1024 * 1024,  // 1MB
        .time_limit = 10.0,           // 10초
        .custom_params = NULL
    };

    knapsack_solution_t* solution = dp_algo->solve(instance, &config);

    // 4. 결과 출력
    if (solution && solution_is_valid(solution, instance)) {
        printf("최적해 발견!\n");
        printf("총 가치: %d\n", solution->total_value);
        printf("총 무게: %d\n", solution->total_weight);
        printf("해결 시간: %.3f초\n", solution->solve_time);
        solution_print(solution, instance);
    } else {
        printf("해를 찾지 못했습니다.\n");
    }

    // 5. 메모리 정리
    solution_destroy(solution);
    instance_destroy(instance);
    free(dp_algo);

    return 0;
}
```

### 2. 알고리즘 비교 예제

```c
// examples/algorithm_comparison.c
#include <stdio.h>
#include <string.h>
#include "knapsack.h"
#include "testing/benchmark.h"

int main() {
    // 문제 인스턴스 로드
    knapsack_instance_t* instance = load_instance_from_file("data/test_instance.txt");

    // 알고리즘 목록
    const char* algorithm_names[] = {
        "dynamic_programming",
        "greedy",
        "branch_bound"
    };
    const size_t num_algorithms = sizeof(algorithm_names) / sizeof(algorithm_names[0]);

    // 알고리즘 배열 생성
    knapsack_algorithm_t* algorithms[num_algorithms];
    for (size_t i = 0; i < num_algorithms; i++) {
        algorithms[i] = registry_create_algorithm(algorithm_names[i]);
    }

    // 벤치마크 설정
    benchmark_config_t benchmark_config = {
        .num_runs = 10,
        .warm_up = true,
        .warm_up_runs = 2,
        .randomize_order = false,
        .timeout = 60.0
    };

    // 벤치마크 실행
    printf("알고리즘 성능 비교 시작...\n");
    benchmark_compare_algorithms(
        (const knapsack_algorithm_t**)algorithms,
        num_algorithms,
        instance,
        &benchmark_config
    );

    // 메모리 정리
    for (size_t i = 0; i < num_algorithms; i++) {
        free(algorithms[i]);
    }
    instance_destroy(instance);

    return 0;
}
```

## 성능 최적화 전략

### 1. 메모리 최적화

#### 1.1 메모리 풀 활용
- 빈번한 할당/해제를 피하기 위한 메모리 풀 사용
- 객체별 특화된 메모리 풀 구현
- 메모리 단편화 최소화

#### 1.2 캐시 친화적 데이터 구조
- 구조체 멤버 순서 최적화
- 메모리 정렬을 통한 캐시 미스 감소
- 데이터 지역성을 고려한 알고리즘 설계

### 2. 계산 최적화

#### 2.1 SIMD 활용
- AVX2/AVX-512를 활용한 벡터화
- 병렬 비교 및 계산 연산
- 컴파일러 내장 함수 활용

#### 2.2 병렬 처리
- OpenMP를 활용한 데이터 병렬성
- pthread를 활용한 작업 병렬성
- 작업 도용(work stealing) 구현

### 3. 알고리즘별 최적화

#### 3.1 동적 계획법 최적화
- 1차원 배열을 활용한 공간 복잡도 감소
- 비트 연산을 활용한 상태 압축
- 메모이제이션 최적화

#### 3.2 분기 한정법 최적화
- 효율적인 상한값 계산
- 우선순위 큐를 활용한 노드 관리
- 병렬 분기 탐색

## 확장성 고려사항

### 1. 다변형 배낭 문제 지원

```c
// 다차원 제약 조건 지원
typedef struct {
    weight_t* weights;          // 각 차원별 무게
    size_t num_dimensions;      // 차원 수
} multi_dimensional_weight_t;

typedef struct {
    weight_t* capacities;       // 각 차원별 용량
    size_t num_dimensions;      // 차원 수
} multi_dimensional_capacity_t;
```

### 2. 스토캐스틱 배낭 문제 지원

```c
// 확률적 값 지원
typedef struct {
    double* value_distribution; // 가치 분포
    double* weight_distribution; // 무게 분포
    size_t num_scenarios;       // 시나리오 수
} stochastic_item_t;
```

### 3. 온라인 배낭 문제 지원

```c
// 실시간 의사결정 지원
typedef struct {
    knapsack_item_t item;       // 새로운 물건
    double arrival_time;        // 도착 시간
    double deadline;            // 결정 마감 시간
} online_item_t;

bool make_online_decision(
    knapsack_instance_t* instance,
    const online_item_t* new_item,
    knapsack_solution_t* current_solution
);
```

## 품질 보증

### 1. 코딩 표준

#### 1.1 네이밍 규칙
- 함수: `snake_case`
- 변수: `snake_case`
- 상수: `UPPER_CASE`
- 타입: `snake_case_t`
- 매크로: `UPPER_CASE`

#### 1.2 코드 스타일
- 들여쓰기: 4 스페이스
- 최대 줄 길이: 100자
- 함수 최대 길이: 50줄
- 파일 최대 길이: 1000줄

### 2. 테스트 전략

#### 2.1 단위 테스트
- 모든 공개 함수에 대한 테스트
- 경계 값 테스트
- 에러 케이스 테스트

#### 2.2 통합 테스트
- 알고리즘 간 결과 일치성 테스트
- 대용량 데이터 테스트
- 메모리 누수 테스트

#### 2.3 성능 테스트
- 시간 복잡도 검증
- 메모리 사용량 모니터링
- 확장성 테스트

### 3. 문서화

#### 3.1 API 문서
- Doxygen을 활용한 자동 문서 생성
- 모든 공개 함수에 대한 상세 설명
- 사용 예제 포함

#### 3.2 사용자 가이드
- 설치 가이드
- 빠른 시작 가이드
- 고급 사용법

#### 3.3 개발자 가이드
- 아키텍처 설명
- 새로운 알고리즘 추가 방법
- 기여 가이드라인

## 결론

본 아키텍처 설계는 배낭 문제를 효율적이고 확장 가능하게 구현하기 위한 체계적인 접근 방법을 제시합니다. 모듈러 설계를 통해 유지보수성을 확보하고, 다양한 최적화 기법을 통해 성능을 향상시키며, 포괄적인 테스트를 통해 품질을 보장합니다.

이 설계를 바탕으로 구현된 시스템은 학술 연구뿐만 아니라 실제 산업 현장에서도 활용할 수 있는 실용적인 도구가 될 것입니다. 또한, 확장성을 고려한 설계로 인해 다양한 변형 문제나 새로운 요구사항에도 유연하게 대응할 수 있을 것입니다.