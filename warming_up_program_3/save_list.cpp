#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>
#include <limits>

#define COUNT(arr) (sizeof(arr) / sizeof(arr[0]))
#define MAX_INDEX 10

typedef struct Point {
	int x = 0;
	int y = 0;
	int z = 0;
} Point;

typedef struct Slot {
	Point point;
	bool active = false;	// true: 데이터 존재, false: 비어 있음
} Slot;

class DataList {
private:
	Slot list[MAX_INDEX];
	bool is_f_aplied = false;

public:
	DataList() {
		// 모든 슬롯을 비활성(빈 칸) 상태로 초기화
		for (int i = 0; i < MAX_INDEX; i++) {
			list[i].active = false;
		}
	}

	void print_list();													// 데이터 출력
	void push_top(int x, int y, int z);									// + x y z: 맨 위에 입력
	void pop_top();														// -: 맨 위에서 삭제
	void push_bottom(int x, int y, int z);								// e x y z: 맨 아래에 입력
	void pop_bottom();													// d: 맨 아래에서 삭제(삭제 후 비어 있는 상태 유지)
	int get_count_vertex();												// a: 저장된 점의 개수 출력
	void shift_down();													// b: 리스트 위치를 한 칸씩 아래로 밀기(원형 시프트)
	void clear_list();													// c: 리스트 비우기
	void toggle_f_mode();												// f: 원점과의 거리 오름차순 정렬 출력 토글 설정
	double get_distance_between(const Point& a, const Point& b);		// 두 점 사이의	거리를 계산하는 헬퍼 함수
	void calculate_min_max_pairs();										// g: 모든 활성 점들의 쌍 중 최장/최단 거리 계산 및 출력

private:
	// 원점과의 거리 계산 헬퍼 함수
	double get_distance_to_origin(const Point& p) {
		return std::sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
	}

	// f 명령어 실행용: 원점 거리 오름차순 정렬 출력
	void print_sorted_by_distance() {
		typedef struct TempItem {
			Point p;
			double dist;
		} TempItem;
		std::vector<TempItem> activeItems;

		for (int i = 0; i < MAX_INDEX; ++i) {
			if (list[i].active) {
				activeItems.push_back({ list[i].point, get_distance_to_origin(list[i].point) });
			}
		}

		std::sort(activeItems.begin(), activeItems.end(), [](const TempItem& a, const TempItem& b) {
			return a.dist < b.dist;
			});

		for (int i = 0; i < MAX_INDEX; ++i) {
			if (i < activeItems.size()) {
				std::cout << i << " | " << activeItems[i].p.x << " " << activeItems[i].p.y << " " << activeItems[i].p.z
					<< "(거리: " << activeItems[i].dist << ")" << std::endl;
			}
			else {
				std::cout << i << " | \n";
			}
		}
		std::cout << "---------------------- (f 모드: 원점 거리 정렬)" << std::endl;
	}
};

// 데이터 출력
void DataList::print_list() {
	if (is_f_aplied) {
		DataList::print_sorted_by_distance();
		return;
	}

	for (int i = MAX_INDEX - 1; i >= 0; --i) {
		if (list[i].active) {
			std::cout << i << " | " << list[i].point.x << " " << list[i].point.y << " " << list[i].point.z << std::endl;
		}
		else {
			std::cout << i << " | \n";
		}
	}
	std::cout << "----------------------" << std::endl;
}

// + x y z: 맨 위에 입력
void DataList::push_top(int x, int y, int z) {
	if (list[MAX_INDEX - 1].active && !list[MAX_INDEX - MAX_INDEX].active) {
		list[MAX_INDEX - MAX_INDEX].point = { x, y, z };
		list[MAX_INDEX - MAX_INDEX].active = true;
		return;
	}

	int top_idx = -1;
	for (int i = 9; i >= 0; --i) {
		if (list[i].active) {
			top_idx = i;
			break;
		}
	}

	if (top_idx < 9) {
		list[top_idx + 1].point = { x, y, z };
		list[top_idx + 1].active = true;
	}
	else {
		std::cout << "리스트가 가득 찼습니다!" << std::endl;
	}
}

// -: 맨 위에서 삭제
void DataList::pop_top() {
	for (int i = 9; i >= 0; --i) {
		if (list[i].active) {
			list[i].active = false;
			return;
		}
	}
}

// e x y z: 맨 아래에 입력
void DataList::push_bottom(int x, int y, int z) {
	if (list[MAX_INDEX - 1].active) {
		std::cout << "리스트가 가득 차서 아래에 입력할 수 없습니다." << std::endl;
		return;
	}

	for (int i = 9; i > 0; --i) {
		list[i] = list[i - 1];
	}

	list[MAX_INDEX - MAX_INDEX].point = { x, y, z };
	list[MAX_INDEX - MAX_INDEX].active = true;
}

// d: 맨 아래에서 삭제(삭제 후 비어 있는 상태 유지)
void DataList::pop_bottom() {
	for (int i = 0; i < MAX_INDEX; ++i) {
		if (list[i].active) {
			list[i].active = false;
			return;
		}
	}
}

// a: 저장된 점의 개수 출력
int DataList::get_count_vertex() {
	int vertex_count = 0;
	for (int i = 0; i < MAX_INDEX; ++i) {
		if (list[i].active) vertex_count++;
	}
	return vertex_count;
}

// b: 리스트 위치를 한 칸씩 아래로 밀기(원형 시프트)
void DataList::shift_down() {
	Slot temp = list[MAX_INDEX - MAX_INDEX];
	for (int i = 0; i < MAX_INDEX - 1; ++i) {
		list[i] = list[i + 1];
	}
	list[MAX_INDEX - 1] = temp;
}

// c: 리스트 비우기
void DataList::clear_list() {
	for (int i = 0; i < MAX_INDEX; i++) {
		list[i].active = false;
	}
}

// f: 원점과의 거리 오름차순 정렬 출력 토글 설정
void DataList::toggle_f_mode() {
	is_f_aplied = !is_f_aplied;
}

// 두 점 사이의	거리를 계산하는 헬퍼 함수(거듭제곱(power) 이용 - std::pow)
double DataList::get_distance_between(const Point& a, const Point& b) {
	return std::sqrt(std::pow(a.x - b.x, 2) + std::pow(a.y - b.y, 2) + std::pow(a.z - b.z, 2));
}

// g: 모든 활성 점들의 쌍 중 최장/최단 거리 계산 및 출력
void DataList::calculate_min_max_pairs() {
	std::vector<Point> activePoints;
	for (int i = 0; i < MAX_INDEX; ++i) {
		if (list[i].active) {
			activePoints.push_back(list[i].point);
		}
	}

	if (activePoints.size() < 2) {
		std::cout << "거리를 계산하려면 최소 2개 이상의 점이 리스트에 있어야 합니다." << std::endl;
		return;
	}

	double max_dist = -1.0;
	double min_dist = 9999999.0;

	Point max_first_p, max_second_p;				// 가장 먼 두 점 저장용
	Point min_first_p, min_second_p;				// 가장 가까운 두 점 저장용

	for (size_t i = 0; i < activePoints.size(); ++i) {
		for (size_t j = i + 1; j < activePoints.size(); ++j) {
			double dist = get_distance_between(activePoints[i], activePoints[j]);

			if (dist > max_dist) {
				max_dist = dist;
				max_first_p = activePoints[i];
				max_second_p = activePoints[j];
			}

			if (dist < min_dist) {
				min_dist = dist;
				min_first_p = activePoints[i];
				min_second_p = activePoints[j];
			}
		}
	}

	// 최종 결과 출력
	std::cout << "===========================================\n";
	std::cout << "1. 가장 먼 두 점\n";
	std::cout << "   - 점 A: (" << max_first_p.x << ", " << max_first_p.y << ", " << max_first_p.z << ")\n";
	std::cout << "   - 점 B: (" << max_second_p.x << ", " << max_second_p.y << ", " << max_second_p.z << ")\n";
	std::cout << "   - 두 점 사이의 거리: " << max_dist << "\n\n";

	std::cout << "2. 가장 가까운 두 점\n";
	std::cout << "   - 점 A: (" << min_first_p.x << ", " << min_first_p.y << ", " << min_first_p.z << ")\n";
	std::cout << "   - 점 B: (" << min_second_p.x << ", " << min_second_p.y << ", " << min_second_p.z << ")\n";
	std::cout << "   - 두 점 사이의 거리: " << min_dist << "\n";
	std::cout << "===========================================\n";
}

int main() {
	DataList data_list;
	std::string command;

	/*const char* menu[11] = { "+ x y z: 리스트의 맨 위에 입력(x, y, z: 숫자)",
		"-: 리스트의 맨 위에서 삭제",
		"e x y z: 리스트의 맨 아래에 입력(명령어 +와 반대의 위치, 리스트에 저장된 데이터 값이 위로 올라감)",
		"d: 리스트의 맨 아래에서 삭제(리스트에서 삭제된 칸이 비어있음)",
		"a: 리스트에 저장된 점의 개수를 출력",
		"b: 점들의 리스트 위치를 한 칸씩 내려 보내기",
		"c: 리스트 비우기(리스트를 비운 후 다시 입력하면 0번부터 저장)",
		"f: 각 점에서 원점과의 거리를 계산 후, 그 값을 정렬하여 오름차순으로 정렬하여 출력. Index 0번부터 빈칸없이 저장하여 출력. 리스트 각 칸의 옆에는 해당 칸의 점과 원점과의 거리를 출력(토글)",
		"g: 리스트에 저장된 점들에서 두 점 간의 모든 조합에 대한 거리를 계산하고 가장 먼 두 점, 가장 가까운 두 점을 출력(두 점의 좌표값과 그 점 사이의 거리, 가장 먼 두 점, 가장 가까운 두 점을 출력하고 그 점 간의 거리도 출력)",
		"q: 프로그램 종료" };*/

	while (true) {
		system("cls");
		data_list.print_list();

		std::cout << "[+] + x y z | [-] - | [e] e x y z | [d] d | [a] 개수 | [b] 시프트 | [c] 비우기 | [f] 정렬 | [g] 두 점 거리 | [q] 종료" << std::endl;

		std::cout << "명령어를 입력해주세요: ";
		std::cin >> command;
		if (command != "+" && command != "-" && command != "e" && command != "d" && command != "a" && command != "b" && command != "c" && command != "f" && command != "g" && command != "q") {
			std::cout << "error! 올바른 명령어를 입력해 주세요.(ex. a)" << std::endl;

			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			system("pause");
			continue;
		}

		if (command == "+") {
			int x, y, z;
			std::cout << "x, y, z를 순서대로 숫자만 입력해주세요.\n" << "입력(ex. 1 1 1): ";
			if (!(std::cin >> x >> y >> z)) {
				std::cout << "error! 올바른 정수 3개를 입력해 주세요.(ex. 1 1 1)" << std::endl;

				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				system("pause");
				continue;
			}
			data_list.push_top(x, y, z);
		}
		else if (command == "-") {
			data_list.pop_top();
		}
		else if (command == "e") {
			int x, y, z;
			std::cout << "x, y, z를 순서대로 숫자만 입력해주세요.\n" << "입력(ex. 1 1 1): ";
			if (!(std::cin >> x >> y >> z)) {
				std::cout << "error! 올바른 정수 3개를 입력해 주세요.(ex. 1 1 1)" << std::endl;

				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				system("pause");
				continue;
			}
			data_list.push_bottom(x, y, z);
		}
		else if (command == "d") {
			data_list.pop_bottom();
		}
		else if (command == "a") {
			std::cout << "현재 저장된 점의 개수: " << data_list.get_count_vertex() << "개" << std::endl;
			system("pause");
		}
		else if (command == "b") {
			data_list.shift_down();
		}
		else if (command == "c") {
			data_list.clear_list();
		}
		else if (command == "f") {
			data_list.toggle_f_mode();
		}
		else if (command == "g") {
			data_list.calculate_min_max_pairs();
			system("pause");
		}
		else if (command == "q") {
			std::cout << "프로그램을 종료합니다." << std::endl;
			break;
		}
	}
	return 0;
}