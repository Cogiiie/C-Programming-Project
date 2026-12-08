/*
 * Тренажёр корейских слов (한국어 단어 트레이너)
 * Computer Programming — C Programming Mini Project
 *
 * Меню:
 *   1. Показать все слова
 *   2. Викторина: выбери перевод
 *   3. Статистика и слова с ошибками
 *   4. Выход
 *
 * ВАЖНО: в Visual Studio добавьте опцию /utf-8
 * (Свойства проекта -> C/C++ -> Командная строка -> Дополнительные параметры),
 * иначе корейские и русские буквы будут отображаться неправильно.
 */

#define _CRT_SECURE_NO_WARNINGS   /* чтобы Visual Studio не ругалась на scanf */

#include <stdio.h>
#include <stdlib.h>   /* rand, srand */
#include <time.h>     /* time */

#ifdef _WIN32
#include <windows.h>  /* нужно только для показа корейских букв в Windows */
#endif

#define COUNT  10     /* сколько слов в словаре */
#define ROUNDS 5      /* сколько вопросов в одной викторине */

/* ---------- Словарь: три массива с одинаковыми номерами ----------
 * Слово номер 0:  korean[0] = "사과", roman[0] = "sagwa", meaning[0] = "яблоко"
 */
char korean[COUNT][20] = {
    "사과", "물", "학교", "친구", "책",
    "고양이", "커피", "바다", "집", "음악"
};

char roman[COUNT][20] = {
    "sagwa", "mul", "hakgyo", "chingu", "chaek",
    "goyangi", "keopi", "bada", "jip", "eumak"
};

char meaning[COUNT][20] = {
    "яблоко", "вода", "школа", "друг", "книга",
    "кошка", "кофе", "море", "дом", "музыка"
};

/* wrongCount[i] — сколько раз мы ошиблись в слове номер i */
int wrongCount[COUNT] = {0};

/* Общие счётчики за всё время работы программы */
int totalCorrect = 0;
int totalWrong = 0;

/* ---------- Объявления функций ---------- */
void print_menu(void);
int  read_number(int min, int max);
void show_words(void);
void quiz_choice(void);
void show_stats(void);

/* =====================================================
 *                        main
 * ===================================================== */
int main(void)
{
    int choice;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   /* включаем UTF-8 в консоли Windows */
#endif

    srand((unsigned int)time(NULL));   /* запускаем генератор случайных чисел */

    do {
        print_menu();
        choice = read_number(1, 4);

        switch (choice) {
        case 1:
            show_words();
            break;
        case 2:
            quiz_choice();
            break;
        case 3:
            show_stats();
            break;
        case 4:
            printf("До встречи! 안녕히 가세요!\n");
            break;
        }
    } while (choice != 4);

    return 0;
}

/* =====================================================
 *                      Функции
 * ===================================================== */

/* Печатаем меню */
void print_menu(void)
{
    printf("\n==============================\n");
    printf("  한국어 단어 트레이너\n");
    printf("  Тренажёр корейских слов\n");
    printf("==============================\n");
    printf("1. Показать все слова\n");
    printf("2. Викторина: выбери перевод\n");
    printf("3. Статистика и ошибки\n");
    printf("4. Выход\n");
    printf("------------------------------\n");
}

/* Просит ввести число от min до max и повторяет запрос, пока ввод неверный */
int read_number(int min, int max)
{
    int number;

    while (1) {
        printf("Ваш выбор: ");

        /* scanf возвращает 1, если удалось прочитать число */
        if (scanf("%d", &number) == 1 && number >= min && number <= max) {
            return number;
        }

        printf("Нужно ввести число от %d до %d.\n", min, max);

        /* очищаем ввод от лишних символов (например, букв) */
        while (getchar() != '\n') {
        }
    }
}

/* Пункт 1: показываем все слова */
void show_words(void)
{
    printf("\n№   Корейский    Произношение   Перевод\n");
    printf("-------------------------------------------\n");

    for (int i = 0; i < COUNT; i++) {
        printf("%-3d %-12s %-14s %s\n", i + 1, korean[i], roman[i], meaning[i]);
    }
}

/* Пункт 2: показываем корейское слово и 3 варианта перевода */
void quiz_choice(void)
{
    int score = 0;

    printf("\n--- Викторина: выбери перевод (%d вопросов) ---\n", ROUNDS);

    for (int round = 1; round <= ROUNDS; round++) {
        int q = rand() % COUNT;          /* номер слова, которое спрашиваем */
        int pos = rand() % 3;            /* на каком месте будет правильный ответ (0, 1 или 2) */
        int options[3] = {-1, -1, -1};   /* номера слов в вариантах ответа */

        options[pos] = q;                /* ставим правильный ответ */

        /* заполняем остальные места случайными словами, но так, чтобы не повторялись */
        for (int i = 0; i < 3; i++) {
            if (i != pos) {
                int w;
                do {
                    w = rand() % COUNT;
                } while (w == options[0] || w == options[1] || w == options[2]);
                options[i] = w;
            }
        }

        printf("\nВопрос %d из %d. Что значит слово  %s  (%s)?\n",
               round, ROUNDS, korean[q], roman[q]);
        for (int i = 0; i < 3; i++) {
            printf("  %d) %s\n", i + 1, meaning[options[i]]);
        }

        int answer = read_number(1, 3);

        if (answer - 1 == pos) {
            printf("Верно! 정답!\n");
            score++;
            totalCorrect++;
        } else {
            printf("Неверно. Правильный ответ: %s\n", meaning[q]);
            wrongCount[q]++;
            totalWrong++;
        }
    }

    printf("\nРезультат: %d из %d\n", score, ROUNDS);
}

/* Пункт 3: общая статистика и список слов, в которых были ошибки */
void show_stats(void)
{
    int total = totalCorrect + totalWrong;
    int hasMistakes = 0;

    printf("\n===== Статистика =====\n");
    printf("Всего ответов: %d\n", total);
    printf("Верных:        %d\n", totalCorrect);
    printf("Ошибок:        %d\n", totalWrong);

    if (total > 0) {
        printf("Точность:      %d%%\n", totalCorrect * 100 / total);
    }

    printf("\nСлова, которые нужно повторить:\n");
    for (int i = 0; i < COUNT; i++) {
        if (wrongCount[i] > 0) {
            printf("  %s (%s) — %s, ошибок: %d\n",
                   korean[i], roman[i], meaning[i], wrongCount[i]);
            hasMistakes = 1;
        }
    }

    if (hasMistakes == 0) {
        printf("  Пока ошибок нет!\n");
    }
}
