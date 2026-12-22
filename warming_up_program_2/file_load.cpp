#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <windows.h>

#define MAX_LINES 10

#define COUNT(arr) (sizeof(arr) / sizeof(arr[0]))

class SentenceFile {
private:
	mutable std::string original_lines[MAX_LINES];
	mutable std::vector<std::string> words[MAX_LINES];
	int line_count = 0;

	// 토글 상태
	bool is_a_aplied = false;
	bool is_c_aplied = false;
	bool is_d_aplied = false;
	bool is_e_aplied = false;
	bool is_f_aplied = false;
	bool is_g_aplied = false;
	bool is_h_aplied = false;

	// g 명령어 전용: 토글 해제할 때 다시 필요
	char replace_from = '\0';
	char replace_to = '\0';

	// 강조 표시 및 숫자 분할 출력을 위한 헬퍼 함수
	void print_processed_line(const std::string& line_str, bool is_e, bool is_h, bool is_c, bool is_i, const std::string& search_target, int& c_count, int& i_count) const;

public:
	bool load_from_file(const std::string& file_name);
	void parse_words();											// 공백 기준으로 원본 -> words[] 채우기
	void print_current_state() const;

	void cmd_toggle_case();						// a
	void cmd_count_words() const;				// b
	void cmd_toggle_capital_highlight();		// c
	void cmd_toggle_reverse_sentence();			// d
	void cmd_toggle_insert_star();				// e
	void cmd_toggle_reverse_words();			// f
	void cmd_toggle_replace_char();				// g
	void cmd_toggle_number_split();				// h
	void cmd_search_words() const;				// i
	void cmd_rotate_sentence_order() const;		// j
};

// 파일 로드
bool SentenceFile::load_from_file(const std::string& file_name) {
	std::ifstream in_file(file_name);			// 파일 열기

	if (!in_file.is_open()) {
		std::cout << "파일을 열 수 없습니다. 다시 한 번 확인해주세요." << " <" << file_name << ">" << std::endl;
		system("pause");
		return false;
	}

	line_count = 0;
	std::string line;

	while (line_count < MAX_LINES && std::getline(in_file, line)) {
		original_lines[line_count++] = line;
	}

	in_file.close();
	parse_words(); // 공백 기준으로 words[] 채우기
	return true;
}

// 공백 기준으로 단어 나누기 (공백 정규화 포함)
void SentenceFile::parse_words() {
	for (int i = 0; i < line_count; ++i) {
		words[i].clear();
		std::string normalized = "";
		bool in_space = false;
		
		// 앞뒤 공백 제거
		int start = 0;
		while (start < original_lines[i].length() && original_lines[i][start] == ' ') {
			start++;
		}
		int end = (int)original_lines[i].length() - 1;
		while (end >= start && original_lines[i][end] == ' ') {
			end--;
		}

		for (int j = start; j <= end; ++j) {
			if (original_lines[i][j] == ' ') {
				if (!in_space) {
					normalized += ' ';
					in_space = true;
				}
			} else {
				normalized += original_lines[i][j];
				in_space = false;
			}
		}

		// 공백 기준으로 나누기
		std::string cur = "";
		for (char c : normalized) {
			if (c == ' ') {
				if (!cur.empty()) {
					words[i].push_back(cur);
					cur = "";
				}
			} else {
				cur += c;
			}
		}
		if (!cur.empty()) {
			words[i].push_back(cur);
		}
	}
}

// 강조 표시 및 숫자 분할 출력을 위한 헬퍼 함수
void SentenceFile::print_processed_line(const std::string& line_str, bool is_e, bool is_h, bool is_c, bool is_i, const std::string& search_target, int& c_count, int& i_count) const {
	char delim = is_e ? '*' : ' ';
	int n = (int)line_str.length();
	std::vector<bool> highlight(n, false);

	// 단어를 식별하고 강조 표시 범위 설정
	int start = -1;
	for (int i = 0; i <= n; ++i) {
		if (i < n && line_str[i] != delim) {
			if (start == -1) {
				start = i;
			}
		}
		else {
			if (start != -1) {
				int end = i; // exclusive
				std::string word = line_str.substr(start, end - start);
				
				bool hl_c = false;
				bool hl_i = false;

				// c: 대문자로 시작하는 경우 (현재 단어의 시작 문자 기준)
				if (is_c && !word.empty() && std::isupper((unsigned char)word[0])) {
					hl_c = true;
					c_count++;
				}

				// i: 대소문자 구분 없이 일치 (부분 문자열/전체 일치 확인)
				if (is_i && !search_target.empty()) {
					std::string w_lower = word;
					for (char& c_char : w_lower) c_char = tolower((unsigned char)c_char);
					std::string t_lower = search_target;
					for (char& c_char : t_lower) c_char = tolower((unsigned char)c_char);
					if (w_lower.find(t_lower) != std::string::npos) {
						hl_i = true;
						i_count++;
					}
				}

				if (hl_c || hl_i) {
					for (int j = start; j < end; ++j) {
						highlight[j] = true;
					}
				}
				start = -1;
			}
		}
	}

	// 문자 단위로 출력
	for (int i = 0; i < n; ++i) {
		// 색상 설정
		if (highlight[i]) {
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10); // 색상 10: 녹색
		} else {
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);  // 색상 7: 기본 밝은 회색
		}

		char c = line_str[i];
		if (is_h && std::isdigit((unsigned char)c)) {
			std::cout << c;
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7); // 줄바꿈을 위해 복원
			std::cout << std::endl;
			// 다음 문자가 구분 기호(공백 또는 *)인 경우 건너뜀
			if (i + 1 < n && line_str[i + 1] == delim) {
				i++;
			}
		} else {
			std::cout << c;
		}
	}
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7); // 색상 복원
}

// 현재 문장 상태 출력
void SentenceFile::print_current_state() const {
	int c_count = 0;
	int i_count = 0;

	for (int i = 0; i < line_count; ++i) {
		// 1. words[i]를 공백으로 결합
		std::string line_str = "";
		for (size_t w = 0; w < words[i].size(); ++w) {
			line_str += words[i][w];
			if (w + 1 < words[i].size()) {
				line_str += " ";
			}
		}

		// 2. g(문자 치환) 활성화 시 적용
		if (is_g_aplied && replace_from != '\0') {
			for (char& c : line_str) {
				if (c == replace_from) {
					c = replace_to;
				}
			}
		}

		// 3. a(대소문자 교체) 활성화 시 적용
		if (is_a_aplied) {
			for (char& c : line_str) {
				if (std::isupper((unsigned char)c)) {
					c = std::tolower((unsigned char)c);
				} else if (std::islower((unsigned char)c)) {
					c = std::toupper((unsigned char)c);
				}
			}
		}

		// 4. d(문장 거꾸로) 활성화 시 적용
		if (is_d_aplied) {
			std::reverse(line_str.begin(), line_str.end());
		}

		// 5. f(단어 거꾸로) 활성화 시 적용
		if (is_f_aplied) {
			char delim = ' ';
			int n = (int)line_str.length();
			std::string processed_f = "";
			int start_idx = -1;
			for (int j = 0; j <= n; ++j) {
				if (j < n && line_str[j] != delim) {
					if (start_idx == -1) {
						start_idx = j;
					}
				} else {
					if (start_idx != -1) {
						std::string word = line_str.substr(start_idx, j - start_idx);
						std::reverse(word.begin(), word.end());
						processed_f += word;
						start_idx = -1;
					}
					if (j < n) {
						processed_f += delim;
					}
				}
			}
			line_str = processed_f;
		}

		// 6. e(공백을 *로) 활성화 시 적용
		if (is_e_aplied) {
			for (char& c : line_str) {
				if (c == ' ') {
					c = '*';
				}
			}
		}

		// 7. print_processed_line을 사용하여 줄 출력
		print_processed_line(line_str, is_e_aplied, is_h_aplied, is_c_aplied, false, "", c_count, i_count);
		std::cout << std::endl;
	}

	if (is_c_aplied) {
		std::cout << std::endl;
		std::cout << "대문자로 시작하는 단어 개수: " << c_count << "개" << std::endl;
	}
}

// a: 모든 문장의 문자들을 대소문자 변경 후 출력(토글)
void SentenceFile::cmd_toggle_case() {
	is_a_aplied = !is_a_aplied;
}

// b: 각 줄의 단어의 개수를 출력
void SentenceFile::cmd_count_words() const {
	system("cls");
	int c_count = 0;
	int i_count = 0;
	for (int i = 0; i < line_count; ++i) {
		// 1. words[i]를 공백으로 결합
		std::string line_str = "";
		for (size_t w = 0; w < words[i].size(); ++w) {
			line_str += words[i][w];
			if (w + 1 < words[i].size()) {
				line_str += " ";
			}
		}

		// 2. g(문자 치환) 활성화 시 적용
		if (is_g_aplied && replace_from != '\0') {
			for (char& c : line_str) {
				if (c == replace_from) c = replace_to;
			}
		}

		// 3. a(대소문자 교체) 활성화 시 적용
		if (is_a_aplied) {
			for (char& c : line_str) {
				if (std::isupper((unsigned char)c)) c = std::tolower((unsigned char)c);
				else if (std::islower((unsigned char)c)) c = std::toupper((unsigned char)c);
			}
		}

		// 4. d(문장 거꾸로) 활성화 시 적용
		if (is_d_aplied) {
			std::reverse(line_str.begin(), line_str.end());
		}

		// 5. f(단어 거꾸로) 활성화 시 적용
		if (is_f_aplied) {
			char delim = ' ';
			int n = (int)line_str.length();
			std::string processed_f = "";
			int start_idx = -1;
			for (int j = 0; j <= n; ++j) {
				if (j < n && line_str[j] != delim) {
					if (start_idx == -1) start_idx = j;
				} else {
					if (start_idx != -1) {
						std::string word = line_str.substr(start_idx, j - start_idx);
						std::reverse(word.begin(), word.end());
						processed_f += word;
						start_idx = -1;
					}
					if (j < n) processed_f += delim;
				}
			}
			line_str = processed_f;
		}

		// 6. e(공백을 *로) 활성화 시 적용
		if (is_e_aplied) {
			for (char& c : line_str) {
				if (c == ' ') c = '*';
			}
		}

		// 7. 줄 출력
		print_processed_line(line_str, is_e_aplied, is_h_aplied, is_c_aplied, false, "", c_count, i_count);

		// 단어 개수 추가!
		std::cout << " (단어 개수: " << words[i].size() << ")";
		std::cout << std::endl;
	}

	if (is_c_aplied) {
		std::cout << std::endl;
		std::cout << "대문자로 시작하는 단어 개수: " << c_count << "개" << std::endl;
	}
	std::cout << std::endl;
	system("pause");
}

// c: 대문자로 시작되는 단어를 찾아 그 단어를 다른 색으로 출력하고, 몇 개 있는지를 계산하여 출력(토글)
void SentenceFile::cmd_toggle_capital_highlight() {
	is_c_aplied = !is_c_aplied;
}

// d: 각 문장 별로 거꾸로 출력(토글)
void SentenceFile::cmd_toggle_reverse_sentence() {
	is_d_aplied = !is_d_aplied;
}

// e: 모든 공백에 “*” 문자 삽입(토글)
void SentenceFile::cmd_toggle_insert_star() {
	is_e_aplied = !is_e_aplied;
}

// f: 공백을 기준으로(*가 삽입되어 있다면 *를 공백으로 취급) 모든 단어들을 거꾸로 출력(토글)
void SentenceFile::cmd_toggle_reverse_words() {
	is_f_aplied = !is_f_aplied;
}

// g: 문자 내부의 특정 문자를 다른 문자로 바꾸기(바꿀 문자와 새롭게 입력할 문자 입력 받음)(토글)
void SentenceFile::cmd_toggle_replace_char() {
	if (is_g_aplied) {
		is_g_aplied = false;
	} else {
		std::cout << "바꿀 문자를 입력하세요: ";
		std::cin >> replace_from;
		std::cout << "새롭게 입력할 문자를 입력하세요: ";
		std::cin >> replace_to;
		is_g_aplied = true;
	}
}

// h: 문장에 있는 숫자를 찾아 숫자 뒤에 오는 문장을 다음 줄로 넘기기(토글)
void SentenceFile::cmd_toggle_number_split() {
	is_h_aplied = !is_h_aplied;
}

// i: 명령어와 단어를 입력하면, 문장들을 모두 출력하면서 입력받은 단어를 찾아 다른 색으로 출력하고, 몇 개 있는지를 계산하여 출력(대소문자 구분x)
void SentenceFile::cmd_search_words() const {
	std::string target;
	std::cout << "검색할 단어를 입력하세요: ";
	std::cin >> target;

	system("cls");
	int c_count = 0;
	int i_count = 0;
	for (int i = 0; i < line_count; ++i) {
		// 1. words[i]를 공백으로 결합
		std::string line_str = "";
		for (size_t w = 0; w < words[i].size(); ++w) {
			line_str += words[i][w];
			if (w + 1 < words[i].size()) {
				line_str += " ";
			}
		}

		// 2. g(문자 치환) 활성화 시 적용
		if (is_g_aplied && replace_from != '\0') {
			for (char& c : line_str) {
				if (c == replace_from) c = replace_to;
			}
		}

		// 3. a(대소문자 교체) 활성화 시 적용
		if (is_a_aplied) {
			for (char& c : line_str) {
				if (std::isupper((unsigned char)c)) c = std::tolower((unsigned char)c);
				else if (std::islower((unsigned char)c)) c = std::toupper((unsigned char)c);
			}
		}

		// 4. d(문장 거꾸로) 활성화 시 적용
		if (is_d_aplied) {
			std::reverse(line_str.begin(), line_str.end());
		}

		// 5. f(단어 거꾸로) 활성화 시 적용
		if (is_f_aplied) {
			char delim = ' ';
			int n = (int)line_str.length();
			std::string processed_f = "";
			int start_idx = -1;
			for (int j = 0; j <= n; ++j) {
				if (j < n && line_str[j] != delim) {
					if (start_idx == -1) start_idx = j;
				} else {
					if (start_idx != -1) {
						std::string word = line_str.substr(start_idx, j - start_idx);
						std::reverse(word.begin(), word.end());
						processed_f += word;
						start_idx = -1;
					}
					if (j < n) processed_f += delim;
				}
			}
			line_str = processed_f;
		}

		// 6. e(공백을 *로) 활성화 시 적용
		if (is_e_aplied) {
			for (char& c : line_str) {
				if (c == ' ') c = '*';
			}
		}

		// 7. c 강조 표시 및 검색 강조 표시와 함께 출력
		print_processed_line(line_str, is_e_aplied, is_h_aplied, is_c_aplied, true, target, c_count, i_count);
		std::cout << std::endl;
	}

	if (is_c_aplied) {
		std::cout << "대문자로 시작하는 단어 개수: " << c_count << "개" << std::endl;
	}
	std::cout << "검색된 단어 \"" << target << "\"의 개수: " << i_count << "개" << std::endl;
	std::cout << std::endl;
	system("pause");
}

// j: 문장의 순서를 바꿔서 출력한다. 즉, 1번 문장 → 2번 문장, 2번 문장 → 3번 문장, … , 9번 문장 → 1번 문장
void SentenceFile::cmd_rotate_sentence_order() const {
	if (line_count <= 1) return;
	std::string last_line = original_lines[line_count - 1];
	std::vector<std::string> last_words = words[line_count - 1];
	for (int i = line_count - 1; i > 0; --i) {
		original_lines[i] = original_lines[i - 1];
		words[i] = words[i - 1];
	}
	original_lines[0] = last_line;
	words[0] = last_words;
}

int main() {
	char user_input;
	const char* menu[11] = { "a: 모든 문장의 문자들을 대소문자 변경 후 출력(토글)",
		"b: 각 줄의 단어의 개수를 출력",
		"c: 대문자로 시작되는 단어를 찾아 그 단어를 다른 색으로 출력하고, 몇 개 있는지를 계산하여 출력(토글)",
		"d: 각 문장 별로 거꾸로 출력(토글)",
		"e: 모든 공백에 “*” 문자 삽입(토글)",
		"f: 공백을 기준으로(*가 삽입되어 있다면 *를 공백으로 취급) 모든 단어들을 거꾸로 출력(토글)",
		"g: 문자 내부의 특정 문자를 다른 문자로 바꾸기(바꿀 문자와 새롭게 입력할 문자 입력 받음)(토글)",
		"h: 문장에 있는 숫자를 찾아 숫자 뒤에 오는 문장을 다음 줄로 넘기기(토글)",
		"i: 명령어와 단어를 입력하면, 문장들을 모두 출력하면서 입력받은 단어를 찾아 다른 색으로 출력하고, 몇 개 있는지를 계산하여 출력(대소문자 구분x)",
		"j: 문장의 순서 변경 후 출력",
		"q: 프로그램 종료" };

	std::string file_name_;
	SentenceFile file;

	while (true) {
		system("cls");

		std::cout << "데이터 파일명을 입력해주세요: ";
		std::cin >> file_name_;

		if (file.load_from_file(file_name_)) break;
	}

	while (true) {
		system("cls");

		// 현재 상태 문장 출력
		file.print_current_state();
		std::cout << "\n--------------------------------------------\n";

		for (int i = 0; i < COUNT(menu); i++) std::cout << menu[i] << std::endl;

		std::cout << "원하시는 옵션을 입력해주세요: ";
		std::cin >> user_input;

		switch (user_input) {
		case 'a':
			file.cmd_toggle_case();
			break;
		case 'b':
			file.cmd_count_words();
			break;
		case 'c':
			file.cmd_toggle_capital_highlight();
			break;
		case 'd':
			file.cmd_toggle_reverse_sentence();
			break;
		case 'e':
			file.cmd_toggle_insert_star();
			break;
		case 'f':
			file.cmd_toggle_reverse_words();
			break;
		case 'g':
			file.cmd_toggle_replace_char();
			break;
		case 'h':
			file.cmd_toggle_number_split();
			break;
		case 'i':
			file.cmd_search_words();
			break;
		case 'j':
			file.cmd_rotate_sentence_order();
			break;
		case 'q':
			std::cout << "프로그램을 종료합니다." << std::endl;
			return 0;
		default:
			break;
		}
	}

	return 0;
}