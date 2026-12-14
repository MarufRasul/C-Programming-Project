# Cafe Order Management System

## 1. 프로젝트 제목 및 목적 (Project Title & Purpose)

**프로젝트 제목:** 카페 주문 관리 시스템 (Cafe Order Management System)

이 프로그램은 콘솔에서 카페 주문을 등록하고 조회하는 간단한 관리 프로그램입니다. 고객 이름, 메뉴, 수량을 입력하면 주문 번호와 결제 금액을 기록하고, 검색·삭제 및 매출 통계를 확인할 수 있습니다.

This console program manages cafe orders. It records a customer's name, selected drink, and quantity, then supports order lookup, deletion, and sales statistics.

## 2. 수행 방식 (Individual Project — 학번: 202436084, 이름: Rasulov Marufjon Olimjon Ugli / 라술로프 마루프존 올림존 우글리)

- **수행 방식:** 개인 프로젝트 (Individual Project)
- **학번 (Student ID):** 202436084
- **이름 (Name):** Rasulov Marufjon Olimjon Ugli / 라술로프 마루프존 올림존 우글리

## 3. 주요 기능 (Key Features)

- 주문 추가: 고객 이름, 메뉴, 수량을 입력하고 고유한 주문 번호를 발급합니다.
- 전체 주문 조회: 현재 저장된 주문과 각 주문의 합계를 표시합니다.
- 주문 검색: 주문 번호로 주문 정보를 찾습니다.
- 주문 삭제: 주문 번호를 확인하고 삭제 여부를 묻습니다.
- 매출 통계: 주문 수, 판매 음료 수량, 총 매출을 계산합니다.
- 입력 검증: 잘못된 숫자, 범위를 벗어난 값, 빈 이름을 다시 입력하도록 안내합니다.
- 메모리 기반 저장: 프로그램 실행 중 최대 100건의 주문을 저장합니다. 프로그램을 종료하면 주문은 저장되지 않습니다.

- **Add order:** Enter a customer name, menu item, and quantity; the system assigns a unique order ID.
- **View orders:** Display every current order and its total price.
- **Search order:** Find an order using its ID.
- **Delete order:** Confirm before removing an order.
- **Sales statistics:** Calculate the number of orders, drinks sold, and total sales.
- **Input validation:** Re-prompts for invalid numbers, out-of-range values, and empty names.
- **In-memory storage:** Holds up to 100 orders while the program is running. Orders are not saved after exit.

## 4. 사용한 C 문법 (C Syntax & Concepts Used)

- `printf`, `scanf`, `fgets`, `strtol`을 사용한 표준 입출력과 입력 검증
- `if/else` 조건문과 메뉴 처리를 위한 `switch`
- 반복 메뉴를 위한 `do-while`, 입력 검증을 위한 `while`, 배열 처리를 위한 `for`
- `char` 배열을 이용한 고객 이름 문자열 처리
- 메뉴 이름 배열과 가격 숫자 배열, 주문 구조체 배열
- `struct Order` 구조체
- 여러 역할로 나눈 사용자 정의 함수
- 함수 인자로 전달하는 배열, 포인터(`*`), 주소 연산자(`&`)

- Standard input/output and input validation with `printf`, `scanf`, `fgets`, and `strtol`
- `if/else` conditionals and `switch` for menu selection
- `do-while` for the interactive menu, `while` for validation, and `for` for array processing
- Customer-name strings stored in a `char` array
- Arrays for menu names and numeric prices, plus an array of order structures
- The `struct Order` data structure
- User-defined functions with separate responsibilities
- Arrays and pointers (`*`) passed to functions, and the address operator (`&`)

## 5. 실행 방법 (How to Compile & Run)

프로젝트 루트 폴더에서 컴파일합니다.

Compile from the project root:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic src/main.c -o main
```

macOS/Linux에서 실행:

Run on macOS/Linux:

```sh
./main
```

Windows에서는 다음 명령으로 컴파일할 수 있습니다.

On Windows, compile with:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic src/main.c -o main.exe
```

그다음 `main.exe`를 실행합니다. (In Command Prompt, run `main.exe`.)

## 6. 실행 화면 (Placeholders for screenshots: `screenshots/screen1.png`, `screenshots/screen2.png`)

다음 위치에 프로그램 실행 화면 캡처를 추가하세요.

Add screenshots of the running program at these paths:

- `screenshots/screen1.png` — 메인 메뉴 및 주문 추가 (Main menu and adding an order)
- `screenshots/screen2.png` — 주문 조회 또는 매출 통계 (Order list or sales statistics)

## 7. 생성형 AI 활용 내용 (How Generative AI like GitHub Copilot was used for menu design, coding, debugging, and documentation)

GitHub Copilot과 같은 생성형 AI를 메뉴 구성 아이디어, 함수와 데이터 구조 초안 작성, 입력 검증 방식 점검, README 문서 작성에 보조 도구로 활용했습니다. 생성된 코드는 직접 읽고 이해한 뒤 컴파일 및 실행으로 확인하고, 최종 제출 전에 본인의 수업 규정에 맞게 AI 사용 사실을 공개해야 합니다.

Generative AI tools such as GitHub Copilot were used as an assistant for menu design, drafting functions and data structures, checking input-validation approaches, and preparing this README. The code should be read and understood, then verified by compiling and running it. Disclose AI assistance according to the course rules before submission.

## 8. 어려움 및 해결 방법 (Challenges & Solutions during development)

- **잘못된 입력으로 메뉴가 반복되거나 멈추는 문제:** `fgets`로 한 줄씩 읽고 `strtol`로 숫자인지와 범위를 확인해 해결했습니다. 긴 입력은 남은 문자를 비운 뒤 다시 요청합니다.
- **주문 삭제 후 배열이 비는 문제:** 삭제된 위치 뒤의 주문을 한 칸씩 앞으로 이동하고 주문 개수를 줄였습니다.
- **주문 식별 문제:** 각 주문에 순차적으로 증가하는 고유 주문 번호를 부여했습니다.
- **총액과 통계 계산:** 반복문으로 주문 배열을 순회해 수량과 매출을 합산합니다.

- **Invalid input causing repeated prompts or a stuck menu:** Read complete lines with `fgets`, parse with `strtol`, and validate the numeric range. Overlong input is drained before retrying.
- **Keeping the order array continuous after deletion:** Shift later entries forward and decrement the order count.
- **Identifying individual orders:** Assign each order a unique, increasing ID.
- **Calculating totals and statistics:** Loop through the order array and accumulate quantities and sales.

## 9. 개발 소감 (Development Reflection / Conclusion)

이번 프로젝트를 통해 배열과 구조체에 데이터를 저장하고, 함수로 기능을 나누어 프로그램을 구성하는 방법을 연습했습니다. 특히 사용자가 잘못 입력해도 프로그램이 안정적으로 계속 동작하도록 입력 검증을 적용했습니다. 앞으로는 파일 입출력을 추가해 프로그램을 종료한 뒤에도 주문을 저장하고 불러올 수 있도록 확장하고 싶습니다.

This project provided practice with storing data in arrays and structures and organizing a program into functions. I also used input validation so the program can recover from invalid user input. A useful next improvement would be file input/output so orders can be saved and loaded between runs.
