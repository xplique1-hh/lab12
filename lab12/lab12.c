#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

struct novel {
    char title[50];
    char author[50];
    int pages;
    float rating;
    int year;
};

typedef struct novel Novel;

/* Объявления функций */
int writefile(char* fname, Novel* a, int size);
int readfile(char* fname, Novel* a, int size);
void show(Novel n);
void input_books(Novel* a, int size);
void show_books(Novel* a, int size);
void select_books(Novel* a, int size);
void show_menu(void);

int main(void)
{
    setlocale(LC_ALL, "Russian");
    system("chcp 1251");

    Novel a[3];
    int count = 0;
    int choice;

    do
    {
        show_menu();
        scanf("%d", &choice);

        if (count == 0 && (choice == 2 || choice == 4 || choice == 5))
        {
            printf("Нет данных. Сначала введите книги или прочитайте их из файла.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            input_books(a, 3);
            count = 3;
            break;
        case 2:
            writefile("novels.txt", a, count);
            break;
        case 3:
            count = readfile("novels.txt", a, 3);
            if (count > 0)
            {
                printf("Прочитано книг из файла: %d\n", count);
            }
            break;
        case 4:
            show_books(a, count);
            break;
        case 5:
            select_books(a, count);
            break;
        case 0:
            printf("Работа завершена.\n");
            break;
        default:
            printf("Неверный выбор. Выберите пункт меню заново.\n");
        }
    } while (choice != 0);

    system("pause");
    return 0;
}

/* Функции */
int writefile(char* fname, Novel* a, int size)
{
    FILE* out;

    if ((out = fopen(fname, "wt")) == NULL)
    {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    for (int i = 0; i < size; i++)
    {
        fprintf(out, "%s %s %d %.1f %d\n",
            a[i].title, a[i].author,
            a[i].pages, a[i].rating, a[i].year);
    }

    fclose(out);
    printf("\nДанные успешно внесены в файл %s!\n\n", fname);
    return 1;
}

int readfile(char* fname, Novel* a, int size)
{
    FILE* in;
    int count = 0;

    if ((in = fopen(fname, "rt")) == NULL)
    {
        printf("Ошибка открытия файла для чтения\n");
        return 0;
    }

    while (count < size && fscanf(in, "%49s %49s %d %f %d",
        a[count].title, a[count].author,
        &a[count].pages, &a[count].rating, &a[count].year) == 5)
    {
        count++;
    }

    fclose(in);
    return count;
}

void show(Novel n)
{
    printf("%s (%s), страниц: %d, оценка: %.1f, год издания: %d\n",
        n.title, n.author, n.pages, n.rating, n.year);
}

void input_books(Novel* a, int size)
{
    printf("В названии и авторе вместо пробелов используйте знак _\n");

    for (int i = 0; i < size; i++)
    {
        printf("\nРоман %d\n", i + 1);

        printf("Название: ");
        scanf("%49s", a[i].title);

        printf("Автор: ");
        scanf("%49s", a[i].author);

        printf("Количество страниц: ");
        scanf("%d", &a[i].pages);

        printf("Средняя оценка (0-10): ");
        scanf("%f", &a[i].rating);

        printf("Год издания: ");
        scanf("%d", &a[i].year);
    }
}

void show_books(Novel* a, int size)
{
    printf("Список книг:\n");
    for (int i = 0; i < size; i++)
    {
        show(a[i]);
    }
    printf("\n");
}

void select_books(Novel* a, int size)
{
    int found = 0;

    printf("Романы с количеством страниц от 100 до 200 и оценкой больше 5:\n");
    for (int i = 0; i < size; i++)
    {
        if (a[i].pages >= 100 && a[i].pages <= 200 && a[i].rating > 5)
        {
            show(a[i]);
            found++;
        }
    }

    if (found == 0)
    {
        printf("Подходящих романов нет.\n");
    }
}

void show_menu(void)
{
    printf("\nМЕНЮ\n");
    printf("1. Ввести три книги\n");
    printf("2. Записать книги в файл\n");
    printf("3. Прочитать книги из файла\n");
    printf("4. Показать все книги\n");
    printf("5. Показать книги: 100-200 страниц и оценка больше 5\n");
    printf("0. Выход\n");
    printf("Ваш выбор: ");
}
