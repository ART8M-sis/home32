// home32.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string.h>

using namespace std;

bool CompareFiles(const char* filename1, const char* filename2) {
    FILE* file1;
    FILE* file2;

    errno_t err1 = fopen_s(&file1, filename1, "r");
    if (err1 != 0) {
        cout << "Error opening file: " << filename1 << '\n';
        return false;
    }

    errno_t err2 = fopen_s(&file2, filename2, "r");
    if (err2 != 0) {
        cout << "Error opening file: " << filename2 << '\n';
        fclose(file1);
        return false;
    }

    bool areIdentical = true;
    int lineNumber = 1;
    char buffer1[256];
    char buffer2[256];

    while (true) {
        char* result1 = fgets(buffer1, sizeof(buffer1), file1);
        char* result2 = fgets(buffer2, sizeof(buffer2), file2);

        if (result1 == NULL && result2 == NULL) {
            break;
        }

        if (result1 == NULL || result2 == NULL) {
            cout << "Files have different sizes\n";
            areIdentical = false;
            break;
        }

        if (strcmp(buffer1, buffer2) != 0) {
            cout << "Difference at line " << lineNumber << ":\n";
            cout << "File 1: " << buffer1;
            areIdentical = false;
        }

        lineNumber++;
    }

    fclose(file1);
    fclose(file2);

    if (areIdentical) {
        cout << "Files are identical\n";
    }

    return areIdentical;
}

bool AnalyzeFile(const char* filename) {
    FILE* file;

    if (fopen_s(&file, filename, "r")) {
        cout << "Error opening file\n";
        return false;
    }

    int chars = 0, lines = 0, vowels = 0, consonants = 0, digits = 0;
    char c;

    while ((c = fgetc(file)) != EOF) {
        if (c == '\n') lines++;

        c = tolower(c);
        if (c >= '0' && c <= '9') digits++;
        else if (c >= 'a' && c <= 'z') {
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') vowels++;
            else consonants++;
        }
    }
	chars = vowels + consonants + digits;

    fclose(file);

    cout << "Characters: " << chars << "\nLines: " << lines + 1
        << "\nVowels: " << vowels << "\nConsonants: " << consonants
        << "\nDigits: " << digits << "\n";

    return true;
}

void CaesarEncryptUkr(const char* inputFile, const char* outputFile, int key) {
    FILE* inFile;
    FILE* outFile;

    fopen_s(&inFile, inputFile, "r");
    fopen_s(&outFile, outputFile, "w");

    if (!inFile || !outFile) {
        cout << "Error opening files\n";
        return;
    }

    char ukrUpper[] = "АБВГҐДЕЄЖЗИІЇЙКЛМНОПРСТУФХЦЧШЩЬЮЯ";
    char ukrLower[] = "абвгґдеєжзиіїйклмнопрстуфхцчшщьюя";

    char ch;

    while ((ch = fgetc(inFile)) != EOF) {
        char* pos;

        if ((pos = strchr(ukrUpper, ch)) != NULL) {
            int index = pos - ukrUpper;
            ch = ukrUpper[(index + key) % 33];
        }
        else if ((pos = strchr(ukrLower, ch)) != NULL) {
            int index = pos - ukrLower;
            ch = ukrLower[(index + key) % 33];
        }
        else if (ch >= 'A' && ch <= 'Z') {
            ch = 'A' + (ch - 'A' + key) % 26;
        }
        else if (ch >= 'a' && ch <= 'z') {
            ch = 'a' + (ch - 'a' + key) % 26;
        }

        fputc(ch, outFile);
    }

    fclose(inFile);
    fclose(outFile);
}

int main() {
    //1
   /* FILE* testFile1;
    FILE* testFile2;

    fopen_s(&testFile1, "test1.txt", "w");
    if (testFile1) {
        fprintf(testFile1, "Hello World!\n");
        fprintf(testFile1, "This is test file 1.\n");
        fprintf(testFile1, "Line 3\n");
        fclose(testFile1);
    }

    fopen_s(&testFile2, "test2.txt", "w");
    if (testFile2) {
        fprintf(testFile2, "Hello World!\n");
        fprintf(testFile2, "This is test file 1.\n");
        fprintf(testFile2, "Line 3\n");
        fclose(testFile2);
    }

    fopen_s(&testFile2, "test3.txt", "w");
    if (testFile2) {
        fprintf(testFile2, "Hello World!\n");
        fprintf(testFile2, "This is test file 3.\n");
        fprintf(testFile2, "Line 3\n");
        fclose(testFile2);
    }

    cout << "Comparing identical files\n";
    CompareFiles("test1.txt", "test2.txt");

    cout << "\nComparing different files\n";
    CompareFiles("test1.txt", "test3.txt");*/
    //2
    /*cout << "\nAnalyzeFile\n";
    AnalyzeFile("test4.txt");*/
    //3
    /*FILE* test;
    fopen_s(&test, "original.txt", "w");
    if (test) {
        fprintf(test, "Test text for encryption verification");
        fclose(test);
    }
    CaesarEncryptUkr("original.txt", "encrypted.txt", 3);*/
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
