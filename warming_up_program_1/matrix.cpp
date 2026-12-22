#include <iostream>
#include <random>
#include <array>
#include <cmath>
#include <vector>

#define COUNT(arr) (sizeof(arr) / sizeof(arr[0]))
#define MATRIX_SIZE 4
#define MATRIX_MIN_VALUE 1
#define MATRIX_MAX_VALUE 9

class Matrix {
private:
	std::array<std::array<double, MATRIX_SIZE>, MATRIX_SIZE> first_matrix_data;
	std::array<std::array<double, MATRIX_SIZE>, MATRIX_SIZE> second_matrix_data;
	std::array<std::array<double, MATRIX_SIZE>, MATRIX_SIZE> answer_matrix_data;
	
	// 전치행렬용 임시 변수
	std::array<std::array<double, MATRIX_SIZE>, MATRIX_SIZE> temp_matrix;
	
	// 원본 백업용 변수
	std::array<std::array<double, MATRIX_SIZE>, MATRIX_SIZE> original_first_matrix;
	std::array<std::array<double, MATRIX_SIZE>, MATRIX_SIZE> original_second_matrix;

public:
	bool is_e_applied = false;
	bool is_f_applied = false;

	Matrix() {
		generate_random();
	}

	void generate_random();
	void print_matrix();
	void print_answer_matrix();
	void restore_original();		// 원본 복구

	void matrix_multiplication();
	void matrix_plus();
	void matrix_minus();
	void determinant();
	void matrix_transposed();
	void find_minimum_and_minus();
	void find_maximum_and_plus();
	void plus_one();
	void minus_one();
};

// 행렬값 랜덤 생성
void Matrix::generate_random() {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> dis(MATRIX_MIN_VALUE, MATRIX_MAX_VALUE);

	for (int i = 0; i < MATRIX_SIZE; i++) {
		for (int j = 0; j < MATRIX_SIZE; j++) {
			first_matrix_data[i][j] = dis(gen);
			second_matrix_data[i][j] = dis(gen);
		}
	}

	original_first_matrix = first_matrix_data;
	original_second_matrix = second_matrix_data;
	is_e_applied = false;
	is_f_applied = false;
}

// nxn 행렬 출력
void Matrix::print_matrix() {
	for (int i = 0; i < first_matrix_data.size(); i++) {
		for (int j = 0; j < first_matrix_data.size(); j++) {
			std::cout << first_matrix_data[i][j] << "  ";
		}
		std::cout << '\n';
	}
	std::cout << '\n';

	for (int i = 0; i < second_matrix_data.size(); i++) {
		for (int j = 0; j < second_matrix_data.size(); j++) {
			std::cout << second_matrix_data[i][j] << "  ";
		}
		std::cout << '\n';
	}
	std::cout << '\n';
}

// 계산된 행렬 출력
void Matrix::print_answer_matrix() {
	for (int i = 0; i < answer_matrix_data.size(); i++) {
		for (int j = 0; j < answer_matrix_data.size(); j++) {
			std::cout << answer_matrix_data[i][j] << "  ";
		}
		std::cout << '\n';
	}
	std::cout << '\n';
	system("pause");
}

// 백업해 둔 원본 데이터로 복구
void Matrix::restore_original() {
	first_matrix_data = original_first_matrix;
	second_matrix_data = original_second_matrix;
}

// 행렬의 곱셈
void Matrix::matrix_multiplication() {
	for (int i = 0; i < answer_matrix_data.size(); i++) {
		for (int j = 0; j < answer_matrix_data.size(); j++) {
			answer_matrix_data[i][j] = 0;
		}
	}

	for (int i = 0; i < answer_matrix_data.size(); i++) {
		for (int j = 0; j < answer_matrix_data[0].size(); j++) {
			for (int k = 0; k < first_matrix_data[0].size(); k++) {
				answer_matrix_data[i][j] += first_matrix_data[i][k] * second_matrix_data[k][j];
			}
		}
	}
}

// 행렬의 덧셈
void Matrix::matrix_plus() {
	for (int i = 0; i < MATRIX_SIZE; i++) {
		for (int j = 0; j < MATRIX_SIZE; j++) {
			answer_matrix_data[i][j] = first_matrix_data[i][j] + second_matrix_data[i][j];
		}
	}
}

// 행렬의 뺄셈
void Matrix::matrix_minus() {
	for (int i = 0; i < MATRIX_SIZE; i++) {
		for (int j = 0; j < MATRIX_SIZE; j++) {
			answer_matrix_data[i][j] = first_matrix_data[i][j] - second_matrix_data[i][j];
		}
	}
}

// 여인수 전개(Cofactor Expansion)를 이용한 N x N 행렬식 계산 헬퍼 함수
static double calculate_determinant(const std::vector<std::vector<double>>& mat) {
	int n = static_cast<int>(mat.size());
	if (n == 1) {
		return mat[0][0];
	}
	if (n == 2) {
		return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];
	}

	double det = 0;
	for (int f = 0; f < n; f++) {
		std::vector<std::vector<double>> submat(n - 1, std::vector<double>(n - 1));
		for (int i = 1; i < n; i++) {
			int sub_j = 0;
			for (int j = 0; j < n; j++) {
				if (j == f) continue;
				submat[i - 1][sub_j] = mat[i][j];
				sub_j++;
			}
		}
		double sign = (f % 2 == 0) ? 1.0 : -1.0;
		det += sign * mat[0][f] * calculate_determinant(submat);
	}
	return det;
}

// 행렬식
void Matrix::determinant() {
	std::vector<std::vector<double>> mat1(MATRIX_SIZE, std::vector<double>(MATRIX_SIZE));
	std::vector<std::vector<double>> mat2(MATRIX_SIZE, std::vector<double>(MATRIX_SIZE));

	for (int i = 0; i < MATRIX_SIZE; i++) {
		for (int j = 0; j < MATRIX_SIZE; j++) {
			mat1[i][j] = first_matrix_data[i][j];
			mat2[i][j] = second_matrix_data[i][j];
		}
	}

	double det1 = calculate_determinant(mat1);
	double det2 = calculate_determinant(mat2);

	std::cout << "First Matrix Determinant: " << det1 << std::endl;
	std::cout << "Second Matrix Determinant: " << det2 << std::endl;
	std::cout << '\n';
	system("pause");
}

// 전치행렬
void Matrix::matrix_transposed() {
	for (int i = 0; i < MATRIX_SIZE; i++) {
		for (int j = 0; j < MATRIX_SIZE; j++) {
			temp_matrix[i][j] = first_matrix_data[i][j];
		}
	}

	for (int i = 0; i < MATRIX_SIZE; i++) {
		for (int j = 0; j < MATRIX_SIZE; j++) {
			first_matrix_data[i][j] = temp_matrix[j][i];
		}
	}

	for (int i = 0; i < MATRIX_SIZE; i++) {
		for (int j = 0; j < MATRIX_SIZE; j++) {
			temp_matrix[i][j] = second_matrix_data[i][j];
		}
	}

	for (int i = 0; i < MATRIX_SIZE; i++) {
		for (int j = 0; j < MATRIX_SIZE; j++) {
			second_matrix_data[i][j] = temp_matrix[j][i];
		}
	}
}

// 최솟값(행)
void Matrix::find_minimum_and_minus() {
	for (int i = 0; i < first_matrix_data.size(); i++) {
		double current_min = first_matrix_data[i][0];

		for (int j = 1; j < first_matrix_data.size(); j++) {
			if (current_min > first_matrix_data[i][j]) {
				current_min = first_matrix_data[i][j];
			}
		}

		for (int k = 0; k < first_matrix_data.size(); k++) {
			first_matrix_data[i][k] -= current_min;
		}
	}

	for (int i = 0; i < second_matrix_data.size(); i++) {
		double current_min = second_matrix_data[i][0];

		for (int j = 1; j < second_matrix_data.size(); j++) {
			if (current_min > second_matrix_data[i][j]) {
				current_min = second_matrix_data[i][j];
			}
		}

		for (int k = 0; k < second_matrix_data.size(); k++) {
			second_matrix_data[i][k] -= current_min;
		}
	}
}

// 최댓값(열)
void Matrix::find_maximum_and_plus() {
	for (int i = 0; i < first_matrix_data.size(); i++) {
		double current_max = first_matrix_data[0][i];

		for (int j = 1; j < first_matrix_data.size(); j++) {
			if (current_max < first_matrix_data[j][i]) {
				current_max = first_matrix_data[j][i];
			}
		}

		for (int k = 0; k < first_matrix_data.size(); k++) {
			first_matrix_data[k][i] += current_max;
		}
	}

	for (int i = 0; i < second_matrix_data.size(); i++) {
		double current_max = second_matrix_data[0][i];

		for (int j = 1; j < second_matrix_data.size(); j++) {
			if (current_max < second_matrix_data[j][i]) {
				current_max = second_matrix_data[j][i];
			}
		}

		for (int k = 0; k < second_matrix_data.size(); k++) {
			second_matrix_data[k][i] += current_max;
		}
	}
}

// +1
void Matrix::plus_one() {
	for (int i = 0; i < first_matrix_data.size(); i++) {
		for (int j = 0; j < first_matrix_data.size(); j++) {
			if (first_matrix_data[i][j] < 10)
			first_matrix_data[i][j] += 1;

			if (first_matrix_data[i][j] > MATRIX_MAX_VALUE)
				first_matrix_data[i][j] = std::fmod(first_matrix_data[i][j], 10.0);
		}
	}

	for (int i = 0; i < second_matrix_data.size(); i++) {
		for (int j = 0; j < second_matrix_data.size(); j++) {
			if (second_matrix_data[i][j] < 10)
				second_matrix_data[i][j] += 1;

			if (second_matrix_data[i][j] > MATRIX_MAX_VALUE)
				second_matrix_data[i][j] = std::fmod(second_matrix_data[i][j], 10.0);
		}
	}
}

// -1
void Matrix::minus_one() {
	for (int i = 0; i < first_matrix_data.size(); i++) {
		for (int j = 0; j < first_matrix_data.size(); j++) {
			first_matrix_data[i][j] -= 1;

			if (first_matrix_data[i][j] < MATRIX_MIN_VALUE - 1)
				first_matrix_data[i][j] = std::fmod(first_matrix_data[i][j] + 10.0, 10.0);
		}
	}

	for (int i = 0; i < second_matrix_data.size(); i++) {
		for (int j = 0; j < second_matrix_data.size(); j++) {
			second_matrix_data[i][j] -= 1;

			if (second_matrix_data[i][j] < MATRIX_MIN_VALUE - 1)
				second_matrix_data[i][j] = std::fmod(second_matrix_data[i][j] + 10.0, 10.0);;
		}
	}
}

int main() {
	Matrix matrix;

	char user_input;
	const char* menu[11] = { "m: 행렬의 곱셈",
		"a: 행렬의 덧셈",
		"d: 행렬의 뺼셈",
		"r: 행렬식의 값",
		"t: 전치 행렬",
		"e: 각 행의 최솟값 추출 및 그 행에서 그 값 빼기",
		"f: 각 열의 최댓값 추출 및 그 열에서 그 값 더하기",
		"+: 행렬의 모든 값에 +1",
		"-: 행렬의 모든 값에 -1",
		"s: 새로운 행렬 생성",
		"q: 프로그램 종료" };

	while (true) {
		system("cls");

		matrix.print_matrix();

		for (int i = 0; i < COUNT(menu); i++) std::cout << menu[i] << std::endl;

		std::cout << "원하시는 옵션을 입력해주세요: ";
		std::cin >> user_input;

		switch (user_input) {
		case 'm':
			matrix.matrix_multiplication();
			matrix.print_answer_matrix();
			break;
		case 'a':
			matrix.matrix_plus();
			matrix.print_answer_matrix();
			break;
		case 'd':
			matrix.matrix_minus();
			matrix.print_answer_matrix();
			break;
		case 'r':
			matrix.determinant();
			break;
		case 't':
			matrix.matrix_transposed();
			break;
		case 'e':
			if (matrix.is_e_applied) {
				matrix.restore_original();
				matrix.is_e_applied = false;
			}
			else {
				matrix.find_minimum_and_minus();
				matrix.is_e_applied = true;
			}
			break;
		case 'f':
			if (matrix.is_f_applied) {
				matrix.restore_original();
				matrix.is_f_applied = false;
			}
			else {
				matrix.find_maximum_and_plus();
				matrix.is_f_applied = true;
			}
			break;
		case '+':
			matrix.plus_one();
			break;
		case '-':
			matrix.minus_one();
			break;
		case 's':
			matrix.generate_random();
			break;
		case 'q':
			std::cout << "프로그램을 종료합니다." << std::endl;
			return 0;
		}
	}

	return 0;
}