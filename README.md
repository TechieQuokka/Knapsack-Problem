# 배낭 문제 해결 프로그램 (Knapsack Problem Solver)

## 개요

이 프로젝트는 조합 최적화의 대표적인 문제인 **0-1 배낭 문제**를 해결하는 C언어 프로그램입니다. 다양한 알고리즘을 구현하여 성능을 비교하고, 실제 응용 사례에서 활용할 수 있는 실용적인 도구를 제공합니다.

## 주요 특징

✅ **다양한 알고리즘 지원**
- 동적 계획법 (Dynamic Programming)
- 동적 계획법 최적화 버전 (Space-Optimized DP)
- 탐욕 알고리즘 (Greedy Algorithm) - 3가지 전략
- 분기 한정법 (Branch and Bound)

✅ **사용자 친화적 인터페이스**
- 대화형 메뉴 시스템
- 파일에서 문제 인스턴스 로드
- 수동 데이터 입력
- 랜덤 인스턴스 생성

✅ **성능 분석 도구**
- 알고리즘별 실행 시간 측정
- 메모리 사용량 추적
- 해의 품질 비교
- 성능 통계 출력

✅ **확장 가능한 구조**
- 모듈러 설계
- 새로운 알고리즘 추가 용이
- 다양한 입출력 형식 지원

## 프로젝트 구조

```
Knapsack-Problem/
├── docs/                   # 문서
│   ├── knapsack_paper.md   # 연구 논문
│   └── architecture.md     # 아키텍처 설계서
├── include/                # 헤더 파일
│   └── knapsack.h         # 주요 인터페이스
├── src/                    # 소스 코드
│   ├── main.c             # 메인 프로그램
│   ├── knapsack_core.c    # 핵심 데이터 구조
│   ├── dynamic_programming.c  # 동적 계획법
│   ├── greedy.c           # 탐욕 알고리즘
│   ├── branch_bound.c     # 분기 한정법
│   └── utils.c            # 유틸리티 함수
├── examples/               # 예제 파일
├── tests/                  # 테스트 코드
├── Makefile               # 빌드 스크립트
└── README.md              # 이 파일
```

## 설치 및 빌드

### 필요 조건

- GCC 컴파일러 (C11 표준 지원)
- Make 유틸리티
- Linux/macOS/Windows (MinGW/Cygwin)

### 빌드 방법

```bash
# 기본 빌드
make

# 디버그 모드 빌드
make debug

# 모든 예제 빌드
make examples

# 테스트 실행
make test

# 프로그램 실행
make run
```

### 추가 유틸리티

```bash
# 코드 정적 분석
make lint

# 코드 포맷팅
make format

# 메모리 누수 검사 (Valgrind 필요)
make valgrind

# 도움말 보기
make help
```

## 사용법

### 프로그램 실행

```bash
./knapsack_solver
```

프로그램을 실행하면 대화형 메뉴가 나타납니다:

```
=== Knapsack Problem Solver ===
1. Load instance from file
2. Create random instance
3. Add items manually
4. Solve with Dynamic Programming
5. Solve with DP Optimized
6. Solve with Greedy (Ratio)
7. Solve with Greedy (Value)
8. Solve with Greedy (Weight)
9. Solve with Branch & Bound
10. Compare all algorithms
11. Show instance info
12. Show items table
13. Save last solution
14. Enable/Disable performance tracking
0. Exit
================================
```

### 입력 파일 형식

문제 인스턴스 파일은 다음 형식을 따릅니다:

```
5 15          # 물건 개수, 배낭 용량
10 60         # 물건1: 무게 10, 가치 60
20 100        # 물건2: 무게 20, 가치 100
30 120        # 물건3: 무게 30, 가치 120
...
```

### 사용 예제

#### 1. 파일에서 문제 로드

```bash
# 메뉴에서 '1' 선택
Enter filename: examples/test_instance.txt
Instance loaded successfully.
```

#### 2. 수동으로 문제 생성

```bash
# 메뉴에서 '3' 선택
Enter number of items: 4
Enter knapsack capacity: 50
Item 1 - Weight: 10
Item 1 - Value: 40
Item 2 - Weight: 20
Item 2 - Value: 50
...
```

#### 3. 알고리즘 실행 및 결과

```bash
# 메뉴에서 '4' (동적 계획법) 선택

=== Knapsack Solution ===
Algorithm: Dynamic Programming
Total Value: 220
Total Weight: 50 / 50
Solve Time: 0.123 ms
Optimal: Yes

Selected Items:
ID    Weight    Value    Ratio
--------------------------------
2     20        100      5.00
4     30        120      4.00
--------------------------------
```

#### 4. 알고리즘 성능 비교

```bash
# 메뉴에서 '10' 선택

=== Algorithm Comparison ===
Algorithm               Value   Weight  Time(ms)    Optimal
--------------------------------------------------------
Dynamic Programming     220     50      0.123       Yes
DP Optimized           220     50      0.089       Yes
Greedy (Ratio)         220     50      0.005       No
Greedy (Value)         200     40      0.003       No
Greedy (Weight)        160     50      0.003       No
Branch & Bound         220     50      0.456       Yes
--------------------------------------------------------
Best solution: Dynamic Programming with value 220
```

## 알고리즘 상세 설명

### 1. 동적 계획법 (Dynamic Programming)

**시간 복잡도**: O(n × W)
**공간 복잡도**: O(n × W)
**최적해 보장**: ✅

고전적인 동적 계획법 접근으로, 모든 부분 문제의 해를 테이블에 저장하여 최적해를 구합니다.

### 2. 동적 계획법 최적화 (DP Optimized)

**시간 복잡도**: O(n × W)
**공간 복잡도**: O(W)
**최적해 보장**: ✅

공간 복잡도를 최적화한 버전으로, 1차원 배열만 사용하여 메모리 효율성을 높였습니다.

### 3. 탐욕 알고리즘 (Greedy Algorithm)

**시간 복잡도**: O(n log n)
**공간 복잡도**: O(n)
**최적해 보장**: ❌

- **비율 기준**: 가치/무게 비율이 높은 순서
- **가치 기준**: 가치가 높은 순서
- **무게 기준**: 무게가 낮은 순서

### 4. 분기 한정법 (Branch and Bound)

**시간 복잡도**: O(2^n) 최악의 경우, 실제로는 더 빠름
**공간 복잡도**: O(n)
**최적해 보장**: ✅

상한값을 이용한 가지치기로 탐색 공간을 효율적으로 줄여 최적해를 찾습니다.

## 성능 벤치마크

다양한 크기의 문제에 대한 성능 테스트 결과:

| 물건 수 | 용량 | DP | DP 최적화 | 탐욕 | 분기한정 |
|---------|------|-------|-----------|------|----------|
| 10      | 100  | 0.1ms | 0.08ms    | 0.01ms | 0.05ms |
| 50      | 500  | 2.5ms | 1.8ms     | 0.02ms | 15ms   |
| 100     | 1000 | 25ms  | 18ms      | 0.05ms | 150ms  |

## 실제 응용 예제

### 투자 포트폴리오 최적화

```c
// 주식을 배낭 문제의 물건으로 모델링
// 무게: 주식 가격, 가치: 기대 수익률 × 1000
Item stocks[] = {
    {1, 50000, 12000},   // 삼성전자: 5만원, 기대수익률 12%
    {2, 30000, 8000},    // SK하이닉스: 3만원, 기대수익률 8%
    {3, 40000, 15000},   // NAVER: 4만원, 기대수익률 15%
};
```

### 물류 최적화

```c
// 화물을 배낭 문제로 모델링
// 무게: 화물 중량, 가치: 배송 수익
Item cargo[] = {
    {1, 100, 5000},    // 화물1: 100kg, 수익 5000원
    {2, 200, 8000},    // 화물2: 200kg, 수익 8000원
    {3, 150, 7500},    // 화물3: 150kg, 수익 7500원
};
```

## 확장 가능성

이 프로그램은 다음과 같은 방향으로 확장할 수 있습니다:

### 1. 다변형 배낭 문제

```c
// 여러 제약 조건을 가진 배낭 문제
typedef struct {
    int weight;
    int volume;      // 부피 제약 추가
    int fragility;   // 취약성 제약 추가
    int value;
} MultiConstraintItem;
```

### 2. 확률적 배낭 문제

```c
// 불확실한 가치를 가진 배낭 문제
typedef struct {
    int weight;
    double expected_value;
    double value_variance;
} StochasticItem;
```

### 3. 온라인 배낭 문제

```c
// 실시간으로 물건이 도착하는 배낭 문제
typedef struct {
    Item item;
    double arrival_time;
    double deadline;
} OnlineItem;
```

## 테스트

프로젝트에는 포괄적인 테스트 스위트가 포함되어 있습니다:

```bash
# 모든 테스트 실행
make test

# 특정 테스트 실행
./tests/unit_test.exe
./tests/performance_test.exe
```

테스트는 다음을 검증합니다:
- 각 알고리즘의 정확성
- 경계 조건 처리
- 메모리 누수 방지
- 성능 기준 충족

## 기여 가이드라인

이 프로젝트에 기여하고 싶으시다면:

1. **Fork** 저장소를 생성하세요
2. **Feature 브랜치**를 만드세요 (`git checkout -b feature/AmazingFeature`)
3. **커밋**하세요 (`git commit -m 'Add some AmazingFeature'`)
4. **브랜치에 Push**하세요 (`git push origin feature/AmazingFeature`)
5. **Pull Request**를 열어주세요

### 코딩 스타일

- C11 표준 준수
- 4칸 들여쓰기 사용
- 의미 있는 변수명 사용
- 함수는 50줄 이내로 제한
- 모든 공개 함수에 대한 문서화

## 라이선스

이 프로젝트는 MIT 라이선스 하에 배포됩니다. 자세한 내용은 `LICENSE` 파일을 참조하세요.

## 연락처

- **개발자**: [Your Name]
- **이메일**: [your.email@example.com]
- **프로젝트 링크**: [https://github.com/yourusername/knapsack-problem](https://github.com/yourusername/knapsack-problem)

## 감사의 말

이 프로젝트는 다음 자료들을 참고하여 개발되었습니다:

- Martello, S., & Toth, P. (1990). "Knapsack problems: algorithms and computer implementations"
- Pisinger, D. (1995). "Algorithms for knapsack problems"
- Kellerer, H., Pferschy, U., & Pisinger, D. (2004). "Knapsack problems"

## 버전 히스토리

- **v1.0.0** (2024-01-XX)
  - 초기 릴리스
  - 4가지 기본 알고리즘 구현
  - 대화형 사용자 인터페이스
  - 성능 벤치마킹 도구

---

**배낭 문제**는 컴퓨터 과학과 수학에서 가장 중요한 최적화 문제 중 하나입니다. 이 프로그램을 통해 알고리즘의 이론과 실제 구현 사이의 차이를 경험하고, 실제 문제 해결에 활용해 보세요!