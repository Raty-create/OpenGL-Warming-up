#define NOMINMAX
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>
#include <Windows.h>
#include <limits>

#define MIN_WIDTH 3
#define MIN_HEIGHT 3
#define MAX_WIDTH 6
#define MAX_HEIGHT 6

namespace InputUtils {
	int getValidatedInput(const std::string& prompt) {
		int value;
		while (true) {
			std::cout << prompt;
			if (std::cin >> value) {
				if (value >= 3 && value <= 6) return value;
				std::cout << "error! 3~6 사이의 숫자만 입력 가능합니다.\n";
				system("pause");
			}
			else {
				std::cout << "error! 잘못된 입력입니다. 숫자를 입력해 주세요.\n";
				system("pause");
				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			}
		}
	}
}

typedef struct Card {
	char value = '*';				// 실제 배정된 소문자 알파벳 or 조커(@)
	bool is_matched = false;		// 짝 맞추기가 완료되었는지에 대한 여부(대문자로 계속 출력)
	bool is_revealed = false;		// 현재 턴에서 일시적으로 뒤집혀서 보이는 상태인지에 대한 여부
} Card;

class CardGame {
private:
	int width = 0;
	int height = 0;
	std::vector<std::vector<Card>> board;		// 동적 2차원 보드 생성

	int max_turns = 15;							// 총 제한 기회
	int remaining_turns = 15;					// 남은 기회
	int score = 0;								// 점수
	bool is_joker_active = false;				// 게임판에 조커가 있는지에 대한 여부

	void setConsoleColor(int color) {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
	}

public:
	CardGame(int w, int h) : width(w), height(h) {
		if (width < MIN_WIDTH) width = MIN_WIDTH; if (width > MAX_WIDTH) width = MAX_WIDTH;
		if (height < MIN_HEIGHT) height = MIN_HEIGHT; if (height > MAX_HEIGHT) height = MAX_HEIGHT;

		resetGame();
	}

	void resetGame();																		// 게임 초기화 및 무작위 셔플
	int getAlphabetColor(char value);														// 알파벳 색깔 지정
	void drawBoard(bool reveal_all = false);												// 게임판 및 스코어 그리기
	bool parseCoord(const std::string& coord, int& row, int& col);							// 입력한 좌표 문자열 행/열 인덱스로 변환
	void selectCards(const std::string& first_coord, const std::string& second_coord);		// 선택한 두 카드의 로직 처리
	void showHint();
	bool checkGameOver();
};

// 게임 초기화 및 무작위 셔플
void CardGame::resetGame() {
	remaining_turns = max_turns;
	score = 0;
	is_joker_active = ((width * height) % 2 != 0);

	std::vector<char> deck;
	int total_cells = width * height;
	int pair_count = is_joker_active ? (total_cells - 1) / 2 : total_cells / 2;

	// 알파벳 'a'부터 순서대로 한 쌍씩 추가
	for (int i = 0; i < pair_count; ++i) {
		char alphabet = 'a' + i;
		deck.push_back(alphabet);
		deck.push_back(alphabet);
	}
	if (is_joker_active) {
		deck.push_back('@');
	}

	// 카드 덱 무작위 셔플
	std::random_device rd;
	std::mt19937 g(rd());
	std::shuffle(deck.begin(), deck.end(), g);

	// 보드에 카드 분배
	board.clear();
	board.resize(height, std::vector<Card>(width));
	int deck_idx = 0;
	for (int r = 0; r < height; ++r) {
		for (int c = 0; c < width; ++c) {
			board[r][c].value = deck[deck_idx++];
			board[r][c].is_matched = false;
			board[r][c].is_revealed = false;
		}
	}
}

// 알파벳 색깔 지정
int CardGame::getAlphabetColor(char value) {
	if (value == '@') return 14;	// 노란색

	int base_color = (value - 'a') % 15;

	if (base_color == 0) base_color = 7;

	return base_color;
}

// 게임판 및 스코어 그리기
void CardGame::drawBoard(bool reveal_all) {
	system("cls");
	std::cout << "=== CARD MATCHING GAME ===\n";
	std::cout << "남은 기회: " << remaining_turns << " | 점수: " << score << "\n\n";

	std::cout << "    ";
	for (int c = 0; c < width; ++c) {
		std::cout << (char)('a' + c) << " ";
	}
	std::cout << "\n   ";
	for (int i = 0; i < width; ++i) {
		std::cout << "--";
	}
	std::cout << "\n";

	for (int r = 0; r < height; ++r) {
		std::cout << r + 1 << " | ";
		for (int c = 0; c < width; ++c) {
			Card& card = board[r][c];

			if (reveal_all || card.is_revealed || card.is_matched) {
				int color = getAlphabetColor(card.value);
				setConsoleColor(color);

				if (card.is_matched) {
					std::cout << (char)std::toupper(card.value) << " ";
				}
				else {
					std::cout << card.value << " ";
				}

				setConsoleColor(7);
			}
			else {
				std::cout << "* ";
			}
		}
		std::cout << "\n";
	}
	std::cout << "\n";
}

// 입력한 좌표 문자열 행/열 인덱스로 변환
bool CardGame::parseCoord(const std::string& coord, int& row, int& col) {
	if (coord.length() < 2) return false;

	char col_char = std::tolower(coord[0]);
	col = col_char - 'a';

	char row_char = coord[1];
	row = row_char - '1';

	if (col < 0 || col >= width || row < 0 || row >= height) {
		return false;
	}
	return true;
}

// 선택한 두 카드의 로직 처리
void CardGame::selectCards(const std::string& first_coord, const std::string& second_coord) {
	int r1, c1, r2, c2;
	if (!parseCoord(first_coord, r1, c1) || !parseCoord(second_coord, r2, c2)) {
		std::cout << "잘못된 자표 입력입니다.\n";
		system("pause");
		return;
	}

	if (r1 == r2 && c1 == c2) {
		std::cout << "동일한 카드를 두 번 선택할 수 없습니다.\n";
		system("pause");
		return;
	}

	if (board[r1][c1].is_matched || board[r2][c2].is_matched) {
		std::cout << "이미 짝이 맞춰지진 카드가 포함되어 있습니다.\n";
		system("pause");
		return;
	}

	board[r1][c1].is_revealed = true;
	board[r2][c2].is_revealed = true;
	drawBoard();

	std::cout << "엔터를 누르면 결과를 확인합니다...";
	std::cin.get();

	Card& first_card = board[r1][c1];
	Card& second_card = board[r2][c2];

	// 선택한 카드 중 조커가 있는 경우
	if (first_card.value == '@' || second_card.value == '@') {
		std::cout << "★조커 매치 성공! 파트너 카드가 자동으로 열립니다.★\n";

		Card& target_card = (first_card.value == '@') ? second_card : first_card;
		char target_val = target_card.value;

		for (int r = 0; r < height; ++r) {
			for (int c = 0; c < width; ++c) {
				if (board[r][c].value == target_val) {
					board[r][c].is_matched = true;
				}
			}
		}
		first_card.is_matched = true;
		second_card.is_matched = true;
		score += 15;	// 조커 보너스 점수
	}
	// 두 소문자가 같은 경우
	else if (first_card.value == second_card.value) {
		std::cout << "짝이 맞았습니다! (+10점)\n";
		first_card.is_matched = true;
		second_card.is_matched = true;
		score += 10;
	}
	// 매치 실패
	else {
		std::cout << "틀렸습니다. 다시 뒤집힙니다. (-2점)\n";
		score -= 2;
	}

	first_card.is_revealed = false;
	second_card.is_revealed = false;
	remaining_turns--;

	system("pause");
}

// h: 힌트
void CardGame::showHint() {
	drawBoard(true);
	std::cout << "3초 동안 카드 공개!";
	Sleep(3000);
}

// 게임 종료 여부
bool CardGame::checkGameOver() {
	if (remaining_turns <= 0) {
		drawBoard(true);
		std::cout << "Game Over! 제한 횟수를 모두 초과했습니다.\n";
		return true;
	}

	for (int r = 0; r < height; ++r) {
		for (int c = 0; c < width; ++c) {
			if (!board[r][c].is_matched) return false;
		}
	}
	drawBoard(true);
	std::cout << "축하합니다! 모든 카드의 짝을 맞추셨습니다! 최종 점수: " << score << "\n";
	return true;
}

int main() {
	int w = InputUtils::getValidatedInput("보드의 가로 크기 입력(3~6): ");
	int h = InputUtils::getValidatedInput("보드의 세로 크기 입력(3~6): ");
	
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	CardGame game(w, h);

	while (true) {
		game.drawBoard();

		if (game.checkGameOver()) {
			std::cout << "다시 시작하시겠습니까?(r: 재시작, q: 종료): ";
			char re;
			std::cin >> re;
			if (re == 'r') {
				game.resetGame();
				std::cout << "게임이 리셋되었습니다.";
				Sleep(2000);
				std::cin.ignore();
				continue;
			}
			else if (re == 'q') {
				std::cout << "게임을 종료합니다.\n";
				break;
			}
			else {
				std::cout << "잘못된 입력입니다.";
				system("pause");
			}
		}

		std::cout << "명령어 입력(ex. a1 b3 | r: 리셋 | h: 힌트 | q: 종료): ";
		std::string input_first_cmd;
		std::cin >> input_first_cmd;

		if (input_first_cmd == "q") {
			std::cout << "게임을 종료합니다.\n";
			break;
		}
		else if (input_first_cmd == "r") {
			game.resetGame();
			std::cout << "게임이 리셋되었습니다.";
			Sleep(2000);
			continue;
		}
		else if (input_first_cmd == "h") {
			game.showHint();
			continue;
		}

		std::string input_second_cmd;
		std::cin >> input_second_cmd;

		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		game.selectCards(input_first_cmd, input_second_cmd);
	}

	return 0;
}