#define NOMINMAX
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <windows.h>
#include <limits>
#include <cstdlib>

#define BOARD_WIDTH 30
#define BOARD_HEIGHT 30
#define MAX_BOARD_WIDTH 40
#define MIN_BOARD_WIDTH 10

class Shape {
public:
	int x, y;          // 기준점(좌상단)
	int width, height; // 도형의 가로, 세로 크기
	char symbol;       // 렌더링 시 사용할 문자 ('O' 또는 'x')

	Shape(int x1, int y1, int x2, int y2, char sym) {
		// 입력값이 정렬되어 들어오지 않을 경우를 대비해 최소/최대값 정렬
		int min_x = std::min(x1, x2);
		int max_x = std::max(x1, x2);
		int min_y = std::min(y1, y2);
		int max_y = std::max(y1, y2);

		this->x = min_x;
		this->y = min_y;
		this->width = max_x - min_x + 1;
		this->height = max_y - min_y + 1;
		this->symbol = sym;
	}

	// 도형의 면적 계산
	int getArea() const {
		return width * height;
	}
};

class Board {
private:
	int board_w, board_h;
	Shape* first_shape;
	Shape* second_shape;

public:
	Board() {
		board_w = BOARD_WIDTH;
		board_h = BOARD_HEIGHT;
		first_shape = nullptr;
		second_shape = nullptr;
	}

	~Board() {
		cleanShapes();
	}

	void setColor(int color) {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
	}

	void cleanShapes();
	void initShapes();				// 도형 좌표 입력받기
	void render();					// 보드 렌더링 및 충돌 처리
	void processCmd();				// 도형 조작
};

void Board::cleanShapes() {
	if (first_shape) { delete first_shape; first_shape = nullptr; }
	if (second_shape) { delete second_shape; second_shape = nullptr; }
}

// 도형 좌표 입력받기
void Board::initShapes() {
	int x1, y1, x2, y2;
	
	// 입력 버퍼에 개행이나 잔여물이 남아있을 수 있으므로 비우기
	std::cin.clear();
	
	std::cout << "\n==================================================\n";
	std::cout << " [1단계] 도형 좌표 입력 단계\n";
	std::cout << "==================================================\n";
	
	std::cout << "-> 도형 1 (O)의 좌표 (x1 y1 x2 y2) 입력: ";
	while (!(std::cin >> x1 >> y1 >> x2 >> y2)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "잘못된 입력입니다. 네 개의 정수를 입력하세요: ";
	}

	first_shape = new Shape(x1, y1, x2, y2, 'O');

	std::cout << "-> 도형 2 (x)의 좌표 (x1 y1 x2 y2) 입력: ";
	while (!(std::cin >> x1 >> y1 >> x2 >> y2)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "잘못된 입력입니다. 네 개의 정수를 입력하세요: ";
	}
	second_shape = new Shape(x1, y1, x2, y2, 'x');
	
	// 남은 개행문자 무시
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// 보드 렌더링 및 충돌 처리
void Board::render() {
	// 보드판 '.'으로 초기화
	std::vector<std::vector<char>> grid(board_h, std::vector<char>(board_w, '.'));

	// 도형 1 렌더링
	if (first_shape) {
		for (int r = 0; r < first_shape->height; ++r) {
			for (int c = 0; c < first_shape->width; ++c) {
				int draw_x = (first_shape->x - 1 + c) % board_w;
				int draw_y = (first_shape->y - 1 + r) % board_h;
				// 음수 좌표 안전 장치
				if (draw_x < 0) draw_x += board_w;
				if (draw_y < 0) draw_y += board_h;

				grid[draw_y][draw_x] = first_shape->symbol;
			}
		}
	}

	// 도형 2 렌더링 및 충돌 처리
	if (second_shape) {
		for (int r = 0; r < second_shape->height; ++r) {
			for (int c = 0; c < second_shape->width; ++c) {
				int draw_x = (second_shape->x - 1 + c) % board_w;
				int draw_y = (second_shape->y - 1 + r) % board_h;
				// 음수 좌표 안전 장치
				if (draw_x < 0) draw_x += board_w;
				if (draw_y < 0) draw_y += board_h;

				// 도형 1과 겹치는 경우 '#'으로 출력
				if (grid[draw_y][draw_x] == 'O') {
					grid[draw_y][draw_x] = '#';
				}
				else {
					grid[draw_y][draw_x] = second_shape->symbol;
				}
			}
		}
	}

	// 화면 출력 (색상 적용)
	std::cout << "\n";
	for (int r = 0; r < board_h; ++r) {
		for (int c = 0; c < board_w; ++c) {
			char ch = grid[r][c];
			if (ch == 'O') {
				setColor(10); // 연한 초록 (도형 1)
			}
			else if (ch == 'x') {
				setColor(14); // 연한 노랑 (도형 2)
			}
			else if (ch == '#') {
				setColor(12); // 연한 빨강 (충돌 표시)
			}
			else {
				setColor(8);  // 회색 (보드 격자 '.')
			}
			std::cout << ch << " ";
		}
		std::cout << "\n";
	}
	setColor(7); // 기본 색상으로 복구

	std::cout << "\n=========================================================================\n";
	std::cout << " [현재 보드 크기: " << board_w << " x " << board_h << "]  (c: 보드 한 칸 늘리기 | d: 보드 한 칸 줄이기)\n";
	std::cout << "-------------------------------------------------------------------------\n";
	std::cout << "  조작 구분  |    도형 1 (";
	setColor(10); std::cout << "O"; setColor(7); std::cout << ") 조작 키      |    도형 2 (";
	setColor(14); std::cout << "x"; setColor(7); std::cout << ") 조작 키\n";
	std::cout << "-------------------------------------------------------------------------\n";
	std::cout << "  위치 이동  |  x / X (우 / 좌 이동)      |  n / N (우 / 좌 이동)\n";
	std::cout << "             |  y / Y (하 / 상 이동)      |  m / M (하 / 상 이동)\n";
	std::cout << "-------------------------------------------------------------------------\n";
	std::cout << "  크기 조절  |  s / S (양축 축소/확대)    |  , / < (양축 축소/확대)\n";
	std::cout << "             |  i / I (X축 확대/축소)     |  . / > (X축 확대/축소)\n";
	std::cout << "             |  j / J (Y축 확대/축소)     |  / / ? (Y축 확대/축소)\n";
	std::cout << "             |  a / A (X확대Y축소/반대)   |  p / P (X확대Y축소/반대)\n";
	std::cout << "-------------------------------------------------------------------------\n";
	std::cout << "  면적 출력  |  b                         |  l\n";
	std::cout << "=========================================================================\n";
	std::cout << " (r: 모든 정보 리셋 및 재입력 | q: 프로그램 종료)\n";
	std::cout << "=========================================================================\n";
}

// 도형 조작
void Board::processCmd() {
	// 두 도형의 좌표를 [1, board_w], [1, board_h] 범위로 정형화(Normalize)
	if (first_shape) {
		first_shape->x = (first_shape->x - 1) % board_w + 1;
		if (first_shape->x <= 0) first_shape->x += board_w;
		first_shape->y = (first_shape->y - 1) % board_h + 1;
		if (first_shape->y <= 0) first_shape->y += board_h;
	}
	if (second_shape) {
		second_shape->x = (second_shape->x - 1) % board_w + 1;
		if (second_shape->x <= 0) second_shape->x += board_w;
		second_shape->y = (second_shape->y - 1) % board_h + 1;
		if (second_shape->y <= 0) second_shape->y += board_h;
	}

	char cmd;
	std::cout << "명령어를 입력하세요: ";
	std::cin >> cmd;

	// 입력 버퍼 비우기 (엔터 개행문자 제거로 무한루프 및 오작동 방지)
	std::cin.clear();
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	if (cmd == 'q' || cmd == 'Q') {
		std::cout << "프로그램을 종료합니다." << std::endl;
		exit(0);
	}

	if (cmd == 'r' || cmd == 'R') {
		cleanShapes();
		board_w = BOARD_WIDTH;
		board_h = BOARD_HEIGHT;
		system("cls");
		initShapes();
		return;
	}

	if (cmd == 'c') {
		if (board_w < MAX_BOARD_WIDTH) {
			board_w++;
			board_h++;
		}
		return;
	}

	if (cmd == 'd') {
		int min_possible_w = std::max(first_shape->width, second_shape->width);
		int min_possible_h = std::max(first_shape->height, second_shape->height);
		int target_w = board_w - 1;
		int target_h = board_h - 1;

		if (target_w >= MIN_BOARD_WIDTH && target_w >= /*(std::max(first_shape->x, second_shape->x) +*/ min_possible_w - 1/*)*/ && target_h >= /*(std::max(first_shape->y, second_shape->y) + */min_possible_h - 1/*)*/) {
			board_w--;
			board_h--;
		}
		else {
			setColor(12);
			std::cout << "\n[Warning] 도형 크기(" << min_possible_w << "x" << min_possible_h << ")가 줄이려는 보드 크기(" << target_w << "x" << target_h << ")보다 큽니다!\n";
			setColor(7);
			system("pause");
			return;
		}
	}

	switch (cmd) {
	// ================= 도형 1 조작 =================
	case 'x': first_shape->x++; break;
	case 'X': first_shape->x--; break;
	case 'y': first_shape->y++; break;
	case 'Y': first_shape->y--; break;
	
	case 's': // 양축 축소
		if (first_shape->width > 1) first_shape->width--;
		if (first_shape->height > 1) first_shape->height--;
		break;
	case 'S': // 양축 확대
		if (first_shape->x + first_shape->width <= board_w) first_shape->width++;
		if (first_shape->y + first_shape->height <= board_h) first_shape->height++;
		break;
	
	case 'i': // X축 확대
		if (first_shape->x + first_shape->width <= board_w) first_shape->width++;
		break;
	case 'I': // X축 축소
		if (first_shape->width > 1) first_shape->width--;
		break;
	
	case 'j': // Y축 확대
		if (first_shape->y + first_shape->height <= board_h) first_shape->height++;
		break;
	case 'J': // Y축 축소
		if (first_shape->height > 1) first_shape->height--;
		break;
	
	case 'a': // X축 확대, Y축 축소
		if (first_shape->x + first_shape->width <= board_w) first_shape->width++;
		if (first_shape->height > 1) first_shape->height--;
		break;
	case 'A': // X축 축소, Y축 확대
		if (first_shape->width > 1) first_shape->width--;
		if (first_shape->y + first_shape->height <= board_h) first_shape->height++;
		break;
	
	case 'b':
		std::cout << "\n[도형 1의 면적] " << first_shape->width << " x " << first_shape->height << " = " << first_shape->getArea() << std::endl;
		system("pause");
		break;

	// ================= 도형 2 조작 =================
	case 'n': second_shape->x++; break;
	case 'N': second_shape->x--; break;
	case 'm': second_shape->y++; break;
	case 'M': second_shape->y--; break;
	
	case ',': // 양축 축소
		if (second_shape->width > 1) second_shape->width--;
		if (second_shape->height > 1) second_shape->height--;
		break;
	case '<': // 양축 확대
		if (second_shape->x + second_shape->width <= board_w) second_shape->width++;
		if (second_shape->y + second_shape->height <= board_h) second_shape->height++;
		break;
	
	case '.': // X축 확대
		if (second_shape->x + second_shape->width <= board_w) second_shape->width++;
		break;
	case '>': // X축 축소
		if (second_shape->width > 1) second_shape->width--;
		break;
	
	case '/': // Y축 확대
		if (second_shape->y + second_shape->height <= board_h) second_shape->height++;
		break;
	case '?': // Y축 축소
		if (second_shape->height > 1) second_shape->height--;
		break;
	
	case 'p': // X축 확대, Y축 축소
		if (second_shape->x + second_shape->width <= board_w) second_shape->width++;
		if (second_shape->height > 1) second_shape->height--;
		break;
	case 'P': // X축 축소, Y축 확대
		if (second_shape->width > 1) second_shape->width--;
		if (second_shape->y + second_shape->height <= board_h) second_shape->height++;
		break;
	
	case 'l':
		std::cout << "\n[도형 2의 면적] " << second_shape->width << " x " << second_shape->height << " = " << second_shape->getArea() << std::endl;
		system("pause");
		break;
	}
}

int main() {
	Board board;

	board.initShapes();
	
	while (true) {
		system("cls");
		board.render();
		board.processCmd();
	}
}
