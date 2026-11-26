
// Лабораторная работа №6
// Выполнил студент
// группы: ИС-126
// Саратовцев Г.А
// Вариант: 10;



/*ИМПОРТ*/
#include <iostream>
#include <fstream>
#include <windows.h>



/*ГЛОБАЛЬНЫЕ КОНСТАНТЫ*/
const std::string PATCH_TEXT_FILE = "C:/Users/falle/OneDrive/Desktop/Практические/Технология_програмирования/ЛБ_6/ЛБ_6/source_code/file.txt";
const size_t MAX_SIZE_TEXT_FILE = 60; 



/*ФУНКЦИИ*/
/*
_________________________
ФУНКЦИЯ НАСТРОЙКИ КОНСОЛИ
_________________________
Выходные данные:
    return -> void;
_________________________

*/
void console_config 
(
    void
)
{
    SetConsoleCP(CP_UTF8);                                              // Установка ввода с консоли UTF-8
    SetConsoleOutputCP(CP_UTF8);                                        // Установка вывода с консоли UTF-8
    setlocale(LC_ALL,".UTF-8");                                         // Установка локали в UTF-8
}

/*
```
__________________________________________
ЗАДЕРЖКА ПО ВРЕМЕНИ (time)
__________________________________________
Входные данные:
    int time <- время задержки в секундах;
Выходные данные:
    return -> void;
__________________________________________
```
*/
void delay 
(
    int time
)
{

    Sleep(time * 1000);

}

/*
```
__________________________________________
ФУНКЦИЯ ОТЧИСТКИ ТЕРМИНАЛА
__________________________________________
Выходные данные:
    return -> void;
__________________________________________
```
*/
void clear_consol 
(
    void
)
{

    system("cls");

}

/*
```
__________________________________________________
ФУНКЦИЯ ВЫВОДИТ СООБЩЕНИЕ НА 2 СЕКУНДЫ
__________________________________________________
Входные данные:
    const std::string message <- Сообщение;
    const int color <- Цвет сообщения:
                        0 - обычный текст;
                        1 - красный;
                        2 - зеленый;
                        3 - желтый;
Выходные данные:
    return -> void;
__________________________________________________
```
*/
void message_2sek
(
    const std::string message,
    const int color = 0
)
{
    /*ВЫБОР ЦВЕТА СООБЩЕНИЯ*/
    switch (color)
    {

        /*КРАСНЫЙ*/
        case 1:
        {

            std::cout << "\033[31m";
            break;

        }

        /*ЗЕЛЕНЫЙ*/
        case 2:
        {

            std::cout << "\033[32m";
            break;

        }

        /*ЖЕЛТЫЙ*/
        case 3:
        {

            std::cout << "\033[33m";
            break;

        }

        /*ПО УМОЛЧАНИЮ*/
        default:
        {

            break;
        
        }

    }

    /*ОТЧИСТКА ТЕРМИНАЛА И ВЫВОД НА 2 СЕК*/
    clear_consol();
    std::cout << message;
    delay(2);
    std::cout << "\033[0m";
    clear_consol();

}

/*
```
_________________________________________________________________
ЗАПИСЬ ТЕКСТА В ФАЙЛ
_________________________________________________________________
Входные данные:
    const std::string& PATCH_TEXT_FILE <- Ссылка на путь к файлу;
    const std::wstring& TEXT <- Строка для записи;
Выходные данные:
    return(int) -> 1 - ошибка, 0 - ошибки нет;
_________________________________________________________________
```
*/
int write_file 
(
    const std::string& PATCH_TEXT_FILE,
    const std::wstring& TEXT
)
{

    /*ОТКРЫТИЕ ФАЙЛА*/
    std::wofstream text_file;
    text_file.open(PATCH_TEXT_FILE,std::ios::out);

    /*ФАЙЛ НЕ НАЙДЕН*/
    if (!text_file.is_open())
    {
        message_2sek("Файл не найден!",1);
        return 1;
    }

    /*КОПИРОВАНИЕ ТЕКСТА*/
    text_file << TEXT;

    /*ЗАКРЫТИЕ ФАЙЛА*/
    text_file.close();

    /*ОШИБОК НЕТ*/
    return 0;

} 

/*
```
_________________________________________________________________
ЧТЕНИЕ ТЕКСТА ИЗ ФАЙЛА
_________________________________________________________________
Входные данные:
    const std::string& PATCH_TEXT_FILE <- Ссылка на путь к файлу;
    const std::wstring& text <- Строка для записи текста;
Выходные данные:
    return(int) -> 1 - ошибка, 0 - ошибки нет;
_________________________________________________________________
```
*/
int read_file 
(
    const std::string& PATCH_TEXT_FILE,
    std::wstring& text  
)
{

    text.clear();

    /*ОТКРЫТИЕ ФАЙЛА*/
    std::wifstream text_file;
    text_file.open(PATCH_TEXT_FILE,std::ios::in);

    /*ФАЙЛ НЕ НАЙДЕН*/
    if (!text_file.is_open())
    {
        message_2sek("Файл не найден!",1);
        return 1;
    }

    /*ФАЙЛ ПУСТОЙ*/
    if (text_file.peek() == WEOF)
    {
        message_2sek("Файл пустой!",1);
        return 1;
    }

    /*ЧТЕНИЕ ТЕКСТА ИЗ ФАЙЛА*/
    std::getline(text_file, text, L'\0');

    /*ЗАКРЫТИЕ ФАЙЛА*/
    text_file.close();

    /*ОШИБОК НЕТ*/
    return 0;

}

/*
```
______________________________________________
ПОИСК СИМВОЛОВ В ТЕКСТЕ
______________________________________________
Входные данные:
    std::wstring& text <- Текст файла;
    const wchar_t SYMBOL <- Символ для поиска;
Выходные данные:
    return -> void;
______________________________________________
```
*/
void search_symbol 
(
    std::wstring& text,
    const wchar_t SYMBOL
)
{

    /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
    int 
    cnt_symbol,
    cnt_cycle;
    
    /*ПОИСК СОВПАДЕНИЙ*/
    cnt_symbol = 0;
    cnt_cycle = 1;
    std::cout << "Позиции символа в тексте: ";
    for (wchar_t symbol : text)
    {

        if (symbol == SYMBOL)
        {
            std::cout << cnt_cycle << " ";
            cnt_symbol++;
        }

        cnt_cycle++;
        
    }

    /*СОВПАДЕНИЙ НЕ НАЙДЕНО*/
    if (cnt_symbol == 0)
    {

        std::cout   << "Совпадений в тексте не найдено";
    
    }
    
}



/*
```
Создать файл file.txt с помощью текстового редактора, 
длина которого не превышает 60 символов. Написать программу, которая: 
    1) выводит текст на экран дисплея 
    2) позволяет ввести символ с клавиатуры 
    3) определяет номер символа в тексте
```
*/
int main
(
    void
)
{

    /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
    int main_mode;                                                      // Режим работы с файлом
    std::wstring text;                                                  // Временная переменная хранит текст файла
    wchar_t symbol;                                                     // Символ для поиска совпадений в файле

    /*НАСТРОЙКА ВВОДА ВЫВОДА КОНСОЛИ*/
    console_config();

    /*ГЛАВНОЕ МЕНЮ*/
    while(true)
    {

        /*МЕНЮ*/
        main_mode = 0;
        clear_consol();
        std::cout   << "ГЛАВНОЕ МЕНЮ\n"
                    << "\t0 - Завершение работы\n"
                    << "\t1 - Ввод текста в файл\n"
                    << "\t2 - Просмотр файла\n"
                    << "\t3 - Поиск символа в тексте\n"
                    << "Выбор режима: ";
        std::cin    >> main_mode;

        /*ВЫБОР РЕЖИМА*/
        switch (main_mode)
        {

            /*ЗАВЕРШЕНИЕ РАБОТЫ*/
            case 0:
            {
                
                message_2sek("ЗАВЕРШЕНИЕ РАБОТЫ!",3);
                exit(0);

            }

            /*ВВОД ТЕКСТА В ФАЙЛ*/
            case 1:
            {
                
                std::wcin.ignore();

                while (true)   
                {

                    text.clear();
                    clear_consol();

                    /*ВВОД ТЕКСТА*/
                    std::cout   << "Ввод текста в файл:\n"
                                << "\tТекст = ";
                    std::getline(std::wcin, text);

                    /*ПРОВЕРКА МАКСИМАЛЬНОГО КОЛИЧЕСТВА СИМВОЛОВ*/
                    if (text.length() <= MAX_SIZE_TEXT_FILE)
                    {

                        /*ФАЙЛ НЕ НАЙДЕН*/
                        if (write_file(PATCH_TEXT_FILE,text)>0)
                        {

                            break;
                        
                        }

                        message_2sek("Текст записан",2);
                        break;

                    }
                    
                    /*ПРЕВЫШЕН ЛИМИТ ТЕКСТА ПОВТОРНЫЙ ВВОД*/
                    message_2sek("Превышен лимит!",1);

                }

                break;

            }

            /*ПРОСМОТР ФАЙЛА*/
            case 2:
            {

                clear_consol();
                
                /*ПРОСМОТР ФАЙЛА ЕСЛИ ВОЗНИКЛА ОШИБКА ВЫХОД В МЕНЮ*/
                std::cout   << "Просмотр файла:\n";
                if (read_file(PATCH_TEXT_FILE,text)>0)
                {

                    break;
                
                }

                /*ВЫВОД ТЕКСТА ФАЙЛА*/
                std::wcout  << L"\tТекст файла : "
                            << text << L"\n";

                /*ПАУЗА И ВЫХОД*/
                system("pause");
                break;
                
            }

            /*ПОИСК СИМВОЛА В ТЕКСТЕ*/
            case 3:
            {

                text.clear();
                std::wcin.ignore();
                clear_consol();

                /*ЧТЕНИЕ ФАЙЛА*/
                read_file(PATCH_TEXT_FILE,text);

                /*ВВОД СИМВОЛА ДЛЯ ПОИСКА*/
                std::cout   << "Поиск символа в тексте:\n"
                            << "\tСимвол: ";
                std::wcin   >> symbol;

                /*ПОИСК ФАЙЛА*/
                search_symbol(text,symbol);

                /*ПАУЗА И ВЫХОД*/
                std::cout   << "\n";
                system("pause");
                break;
                
            }
        
        }

    }

}



















































































































































































































































































//Fallen777Angel