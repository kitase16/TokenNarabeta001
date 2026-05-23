#include <cstdio>
#include <string>
#include <vector>
#include <cstdint>

#include <conio.h>

struct Word {
	std::string text;
	std::int32_t count = 0;
	std::int32_t Total = 0;
};


int main() {

	std::vector<Word> words;
	Word W;

	std::vector<std::vector<Word>> Lines;

	bool F = true;

	printf("Type it!\n>>");


	int before = 0;

	while (int ch = _getch()) {
		std::printf("\n\033[2J\033[H>>%s", W.text.c_str());


		if (ch == 27) {
			break;
		}
		if (ch == '\b' && W.text.empty()) {
			continue;
		}
		if (ch == '\n' && W.text.empty()) {
			continue;
		}
		if (ch == ' ' && W.text.empty()) {
			continue;
		}
		if (ch == '@') {
			F = !F;
			continue;
		}


		W.text += ch;
		W.count++;
		W.Total += ch;


		if (ch == '\b') {
			if (!W.text.empty()) {
				W.text.pop_back();
				W.count--;
				W.Total -= before;
			}
		}

		if (ch == ' ') {
			W.text.pop_back();
			W.count--;
			W.Total -= before;

			words.push_back(W);
			
			W.text.clear();
			W.count = 0;
			W.Total = 0;
		}

		if (ch == '\n') {
			W.text.pop_back();
			W.count--;
			W.Total -= before;
			
			words.push_back(W);
			
			W.text.clear();
			W.count = 0;
			W.Total = 0;

			Lines.push_back(words);//why knot works without & ??????????????????????????????????????????		
			words.clear();
		}


		std::printf("\n");
		for (auto& word : words) {
			if (F) {
				std::printf("[%d:%d:%c]", word.count, word.Total, (char)(word.Total / (word.count ? word.count : 1)));
			}
			for (auto& c : word.text) {
				std::printf("%c", c);
			}
			putchar(' ');
		}

		std::printf("\n\n");
		for (auto& line : Lines) {
			for (auto& word : line) {
				if (F) {
					std::printf("[%d:%d:%c]", word.count, word.Total, (char)(word.Total / (word.count ? word.count : 1)));
				}
				for (auto& c : word.text) {
					std::printf("%c", c);
				}
				putchar(' ');
			}
			std::printf("\n");
		}
		before = ch;
	}

	Lines.clear();

	return 0;
}