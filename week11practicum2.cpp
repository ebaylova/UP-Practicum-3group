// week11practicum.2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
//task1
unsigned strlen(char str[]) {
	unsigned size = 0;
	int i = 0;
	while (str[i] != '\0') {
		size++;
		i++;
	}
	return size;
}
//task2
char* strcpy1(char* ptr, const char* copy) {
	char* start = ptr;
	while (*copy) {
		*ptr = *copy;
		ptr++;
		copy++;
	}
	*ptr = '\0';
	return start;//bez ukazatel vrushta cqloto
}
//task3
char *strcat(char str1[], char str2[]) {
	int i = 0;
	static char res[200];
	while (str1[i]) {
		res[i] = str1[i];
		i++;
	}
	int j = 0;
	while (str2[j]) {
		res[i] = str2[j];
		i++;
	    j++;
	}
	res[i] = '\0';
	return res;
}
//task4
int strcmp(char first[], char second[]) {
	int i = 0;
	while (first[i] || second[i]) {
		if (first[i] == '\0'&& second[i]!='\0') return -1;
		if (first[i] != '\0' && second[i] == '\0') return 1;
		if (first[i] == '\0' && second[i] == '\0') return 0;
		if (first[i] > second[i]) return 1;
		if (first[i] < second[i]) return -1;
		i++;
	}
	return 0;
}
//task5
int atoi(char str[]) {
	int i = 0;
	int res = 0;
	int sign = 1;
	if (str[i] == '-') {
		sign = -1;
		i++;
	}
	if (str[i] == '+') {
		sign = 1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9') {
		res = res*10 +(str[i]-'0');
		i++;
	}
	return res*sign;
}
//task6
bool isLowerCase(char ch) {
	if (ch >= 'a' && ch <= 'z') return true;
	return false;
}
bool isUpperCase(char ch) {
	if (ch >= 'A' && ch <= 'Z') return true;
	return false;
}
bool checkstr(const char* ptr) {
	if (!ptr || *ptr == '\0') return false;
	while (*ptr) {
		if (!isLowerCase(*ptr) && !isUpperCase(*ptr)) return false;
		if (*(ptr + 1) != '\0') {
			if (isLowerCase(*ptr) && isLowerCase(*(ptr + 1))) return false;//ako e *ptr+1 ot a shte stane b a ne sledwashta kletka
			if (isUpperCase(*ptr) && isUpperCase(*(ptr + 1)))return false;
		}
		ptr++;
    }
	return true;
}
//task7
void removeSymbol(char* str, char symbol1) {
	if (!str||*str=='\0') return;//str==null ili 1viqt simwol e 0
	int j = 0;
	for (unsigned i = 0;str[i] != '\0';i++) {
		if (str[i] != symbol1) {
			str[j] = str[i];
			j++;
		}
	}
	str[j] = '\0';
	std::cout << str;
}
void changeSymbol(char* str, char symbol1, char symbol2) {
	if (!str || *str == '\0') return;
	for (unsigned i = 0;str[i] != '\0';i++) {
		if (str[i] == symbol1) {
			str[i] = symbol2;
		}
	}
	std::cout << str;
}
void countTheTimesASymbolIsFound(const char* str, char symbol1) {
	if (!str || *str == '\0') return;
	int counter = 0;
	for (unsigned i = 0; str[i] != '\0';i++) {
		if (str[i] == symbol1) counter++;
	}
	std::cout << counter;
}
//task8
bool isSubString(const char* s1, const char* s2) {
	if (!s1 || *s1 == '\0' || !s2 || *s2 == '\0') return false;
	for (unsigned i = 0; s1[i] != '\0';i++) {
		unsigned j = 0;
			while (s2[j]!='\0'&&s1[i+j]==s2[j]) {
				 j++;

			}
		if (s2[j] == '\0') return true;
	}
	return false;
}
//task9
unsigned getWordCount(const char* sentence) {
	if (!sentence) return 0;
	bool isWord = false;
	unsigned counter = 0;
	for (unsigned i = 0;sentence[i] != 0;i++) {
		if (sentence[i] == '.' || sentence[i] == ',' || sentence[i] == '!' || sentence[i] == '?' || sentence[i] == '(' || sentence[i] == ')' || sentence[i] == ':' || sentence[i] == ';'|| sentence[i] == ' '|| sentence[i] == '\t') {
			isWord = false;
		}
		else if(!isWord) {//broi cqla duma zashtoto ne vliza pri sledvashta bukwa
			isWord = true;
			counter++;
		}
	}
	return counter;
}
//task10
void transform(char* str) {
	if (!str) return;
	for (unsigned i = 0;str[i] != 0;i++) {
		if (str[i] >= 'a' && str[i] <= 'z') str[i] -= ' ';
		else if (str[i] >= 'A' && str[i] <= 'Z') str[i] += ' ';
		else if (str[i] >= '0' && str[i] <= '9') {
			if (str[i] + '5' < 10) str[i] = str[i] + '5';
			else str[i] = (str[i]-'0')%10 + 5;
		}
		else if (str[i] == '@' || str[i] == '!' || str[i] == '?' || str[i] == '#' ||
			str[i] == '%' || str[i] == '&' || str[i] == '$') {
			str[i] = '*';
		}
	}
	std::cout << str;
}
//rabota s failove

//task1
int getFileSize(const char* fileName) {
	std::ifstream file(fileName, std::ios::binary);
	if (!file) return -1;
	file.seekg(0, std::ios::end);
	return file.tellg();
}
//task2
int countLinesInFile(const char* fileName) {
	std::ifstream file(fileName, std::ios::binary);
	if (!file) return -1;
	char symbol;
	unsigned lines = 0;
	unsigned lastsymbol;
	while (file) {
		file.get(symbol);
		if (symbol == '\n') lines++;
		lastsymbol = symbol;
	}
	if (lastsymbol != '\n') lines++;
	return lines;
}
//task
void printFilesContent1() {
	std::ifstream in("week11practicum2.cpp");
	if (!in) {
		std::cout << "The file can't be opened";
		return;
	}
	char line[1024];
	while(in.getline(line, sizeof(line))) {
		std::cout << line<<"\n";
	}
}

//task4
void printFilesContent(const char* fileName) {
	std::ifstream in(fileName);
	if (!in) {
		std::cout << "The file can't be opened";
		return;
	}
	char symbol;
	while (in.get(symbol)) {
		std::cout << symbol;
	}
}

void printFilesContent2(const char* fileName) {
	std::ifstream in(fileName);
	if (!in) {
		std::cout << "The file can't be opened";
		return;
	}
	char line[1024];
	while (in.getline(line, sizeof(line))) {
		std::cout << line << '\n';
	}
}
//task5
void sumAndProductFromFile1ToFile2(const char* fileName1, const char* fileName2) {
	std::ifstream in(fileName1);
	if (!in) {
		std::cout << "The file can't be opened";
		return;
	}
	int num1, num2;
	if (!(in>>num1>>num2)) {
		std::cout << "The file doesn't contain two integers";
		return;
	}
	std::ofstream out(fileName2);
	if (!out) return;
	out << num1 + num2;
	out << ' ';
	out << num1 * num2;
	out << '\n';
}



int main()
{
//task1
	 //std::cout << "Task 1\n";
	 //std::cout << "Enter a string: ";
	 //char str1[100];
	 //std::cin.getline(str1, 100);
	 //std::cout << strlen(str1);
 //task2
	//std::cout << "\nTask 2\n";
	//std::cout << "Enter a string: ";
	//char str21[100];
	//char str22[100];
	//std::cin.getline(str21, 100);
	//std::cout << strcpy1(str22, str21);
//task3
	//std::cout << "\nTask 3\n";
	//char str31[100];
	//std::cout << "Enter first string: ";
	//std::cin.getline(str31, 100);
	//char str32[100];
	//std::cout << "Enter second string: ";
	//std::cin.getline(str32, 100);
	//std::cout << strcat(str31, str32);
//task4
	//std::cout << "\nTask 4\n";
	//char str41[100];
	//std::cout << "Enter first string: ";
	//std::cin.getline(str41, 100);
	//char str42[100];
	//std::cout << "Enter second string: ";
	//std::cin.getline(str42, 100);
	//std::cout << strcmp(str41, str42);
//task5
	//std::cout << "\nTask 5\n";
	//char str5[100];
	//std::cout << "Enter a string: ";
	//std::cin.getline(str5, 100);
	//std::cout << atoi(str5);
//task6
//	std::cout << "\nTask 6\n";
//	char str6[100];
//	std::cout << "Enter a string: ";
//	std::cin.getline(str6, 100);
//	std::cout << checkstr(str6);
////task7
//	std::cout << "\nTask 7\n";
//	char str71[100];
//	char symbol71;
//	std::cout << "\nEnter a string and a symbol to remove: ";
//	std::cin.getline(str71, 100);
//	std::cin>>symbol71;
//    removeSymbol(str71, symbol71);
//
//	std::cout << "\nEnter a string:" 
//	char str72[100];
//	char symbol721;
//	char symbol722;
//	std::cin.ignore(1000, '\n');
//	std::cin.getline(str72, sizeof(str72));
// 	std::cout<<"\nEnter 2 symbols to change: ";
//	std::cin >> symbol721 >> symbol722;
//	changeSymbol(str72, symbol721, symbol722);
//
//	std::cout << "\nEnter a string :" 
	//char str73[100];
	//char symbol73;
	//std::cin.ignore(100, '\n');
	//std::cin.getline(str73, sizeof(str73));
	//std::cout<<"\nEnter a symbol to count how many times it's found in the string: ";
	//std::cin >> symbol73;
	//countTheTimesASymbolIsFound(str73, symbol73);
//task8
	//std::cout << "\nTask8\n";
	//std::cin.ignore(100, '\n');
	//std::cout << "\nEnter string 1:";
	//char s1[100];
	//std::cin.getline(s1, sizeof(s1));
	//std::cout << " Enter string 2 to check if it is a substring of the first : ";
	//char s2[100];
	//std::cin.getline(s2, sizeof(s2));
	//if(isSubString(s1, s2)) {
	//	std::cout << "true";
	//}
 //   else {
	//std::cout << "false";
 //   }
//task9	
	//std::cout << "\nTask9\n";
	//std::cout << "\nEnter a sentence to count its words: ";
	//char sentence[100];
	//std::cin.getline(sentence, sizeof(sentence));
	//std::cout << getWordCount(sentence);
//task10
	//std::cout << "\nTask10\n";
	//std::cout << "Enter a string: ";
	//char str10[100];
	//std::cin.getline(str10, sizeof(str10));
	//transform(str10);

////task 1
//	std::cout << "\nTask1\n";
//	std::cout << "Enter file name to get its size: ";
//	char filename1[1024];
//	std::cin.getline(filename1, sizeof(filename1));
//	std::cout << getFileSize(filename1);

////task 2
//	std::cout << "\nTask 2\n";
//	std::cout << "Enter file name to get the number of its lines: ";
//	char filename2[1024];
//	std::cin.getline(filename2, sizeof(filename2));
//	std::cout << countLinesInFile(filename2);

////task3
//	std::cout << "\nTask 3\n";
//	printFilesContent1();

//////task 4
//	std::cout << "\nTask 4\n";
//	std::cout << "Enter file name to get its content: ";
//	char filename4[1024];
//	std::cin.getline(filename4, sizeof(filename4));
//	printFilesContent(filename4);

////task5
	std::cout << "\nTask 5\n";
	char filename51[1024] = "2intsfortask5.txt";
	char filename52[1024] = "emptyfilefortask5.txt";
	std::cout << "Reading from file 1 ( " << filename51 << ") with content: ";
	printFilesContent2(filename51);
	sumAndProductFromFile1ToFile2(filename51, filename52);
	std::cout << "\nResult written to file 2 (" << filename52 << ") with content: ";
	printFilesContent2(filename52);

}

