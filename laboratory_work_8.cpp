
// Лабораторная работа №8
// Выполнил студент
// группы: ИС-126
// Саратовцев Г.А.
// Вариант: 10



/*-------------------------------------------------------------ИМПОРТ-------------------------------------------------------------*/
#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
#include <variant>



/*------------------------------------------------------ГЛОБАЛЬНЫЕ ФУНКЦИИ--------------------------------------------------------*/

/*УСТАНОВКА КОДИРОВКИ КОНСОЛИ*/
void console_config(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL,".UTF-8");
}

/*ОТЧИСТКА КОНСОЛИ*/
void clear_consol(void) {system("cls");}

/*
```
ВЫВОД СООБЩЕНИЯ В ТЕРМИНАЛ
____________________________________________________________________________________________________________
const std::variant<std::string,std::wstring>  messange = std::string("")    - сообщение;
const bool pause = true                                                     - пауза;
const bool clear = true                                                     - отчистка терминала;
const std::string color = ""                                                - цвет (red,green,yellow);
```
*/
void messange_consol
(   
    const std::variant<std::string,std::wstring>  messange = std::string(""),
    const bool pause = true,
    const bool clear = true,
    const std::string color = ""
)
{
    /*ОТЧИСТКА ТЕРМИНАЛА*/
    if(clear)clear_consol();
    /*УСТАНОВКА ЦВЕТА*/
    if (color == "red")         std::cout << "\033[31m";
    else if (color == "green")  std::cout << "\033[32m";
    else if (color == "yellow") std::cout << "\033[33m";
    /*ВЫВОД СООБЩЕНИЯ*/
    if (std::holds_alternative<std::wstring>(messange)) std::wcout << std::get<std::wstring>(messange);
    else std::cout << std::get<std::string>(messange);
    std::cout << "\033[0m";
    /*ПАУЗА*/
    if (pause) system("pause");
}

/*
```
ВЫВОД СООБЩЕНИЯ С ЗАДЕРЖКОЙ
____________________________________________________________________________________________________________
const std::variant<std::string,std::wstring>  messange = std::string("")    - сообщение;
const size_t delay = 2                                                      - задержка(сек);
const std::string color = ""                                                - цвет (red,green,yellow);
```
*/
void messange_consol_with_delay
(
    const std::variant<std::string,std::wstring>  messange = std::string(""),
    const size_t delay = 2,
    const std::string color = ""
    
)
{
    /*ВЫВОД СООБЩЕНИЯ*/
    messange_consol(messange,false,true,color);
    /*ЗАДЕРЖКА*/
    Sleep(delay*1000);
    /*ОТЧИСТКА ТЕРМИНАЛА*/
    clear_consol();
}



/*------------------------------------------------------------ОБЬЕКТЫ-------------------------------------------------------------*/

/*
```
КЛАСС СТУДЕНТ
______________________________________________________________________________
Переменные:
    std::wstring name                                       - имя;
    std::wstring surname                                    - фамилия;
    std::wstring father_name                                - отчество;
    int age                                                 - возраст;
    int id                                                  - идентефикационный номер;
Входные данные:
    const std::wstring new_name = L"name"                   - имя;
    const std::wstring new_surname = L"surname"             - фамилия;
    const std::wstring new_father_name = L"father_name"     - отчество;
    const int new_age = 0                                   - возраст;
    const int new_id = 0                                    - идентефикационный номер;
Функции: 
    get_initials                                            - получение инициалов;
```
*/
class Student
{
    public:

        /*-------------------------------------------------ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ--------------------------------------------------*/
        std::wstring 
        name,                                                                               // Имя студента
        surname,                                                                            // Фамилия 
        father_name;                                                                        // Отчество
        int 
        age,                                                                                // Возраст 
        id;                                                                                 // Идентификационный номер

        /*-------------------------------------------------ИНИЦИАЛИЗАЦИЯ КЛАССА--------------------------------------------------*/
        Student
        (
            const std::wstring new_name = L"name",
            const std::wstring new_surname = L"surname",
            const std::wstring new_father_name = L"father_name",
            const int new_age = 0,
            const int new_id = 0
        )
        {
            /*ИНИЦИАЛИЗАЦИЯ ПЕРЕМЕННЫХ*/
            name = new_name;
            surname = new_surname;
            father_name = new_father_name;
            age = new_age;
            id = new_id;
            /*ВЫВОД СООБЩЕНИЯ НА 2 СЕК*/
            messange_consol(L"ДОБАВЛЕН НОВЫЙ СТУДЕНТ:\nФамилия - "+surname+L"\nИмя - "+name+L"\nОтчество - "+father_name+L"\nВозраст - "+std::to_wstring(age)+L"\nID = "+std::to_wstring(id)+L"\n");
        }

        /*-------------------------------------------------------ФУНКЦИИ---------------------------------------------------------*/
        
        /*ПОЛУЧЕНИЯ ИНИЦИАЛОВ СТУДЕНТА*/
        std::wstring get_initials (void){return surname + L" " + static_cast<wchar_t>(std::towupper(name[0])) + L"." + static_cast<wchar_t>(std::towupper(father_name[0])) + L".";}
        
};



/*
КЛАСС ГРУППА
___________________
Функции:
main - главный цикл
*/
class StudentsGroup
{

    public:
            
        /*-------------------------------------------------ИНИЦИАЛИЗАЦИЯ КЛАССА--------------------------------------------------*/
        StudentsGroup(void)
        {
            new_groyp_page();
            back_id = 0;
        }

        /*-------------------------------------------------------ФУНКЦИИ---------------------------------------------------------*/
        
        /*ГЛАВНЫЙ ЦИКЛ*/
        void main(void){main_page();}

    private:

        /*-------------------------------------------------ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ--------------------------------------------------*/
        std::wstring 
        faculty,                                                                            // факультет
        name_group,                                                                         // имя группы
        specialty_code;                                                                     // код специальности
        std::vector<Student> 
        group;                                                                              // вектор студентов
        int 
        back_id;                                                                            // последний id

        /*------------------------------------------------ФУНКЦИИ РАБОТЫ С ГРУПОЙ-------------------------------------------------*/

        /*
        ```
        ИЗМИНЕНИЕ КОДА СПЕЦИАЛЬНОСТИ
        _____________________________________________________________________________
        std::wstring new_specialty_code = L"specialty_code" - новый код специальности
        ```
        */
        void new_specialty_code(std::wstring new_specialty_code = L"specialty_code")
        {
            /*ВЫВОД СООБЩЕНИЯ НА 2 СЕК*/
            messange_consol_with_delay(L"\nКод специальности "+specialty_code+L" заменен на "+new_specialty_code+L"!",2,"green");
            /*ПЕРЕЗАПИСЬ КОДА СПЕЦИАЛЬНОСТИ*/
            specialty_code = new_specialty_code;
        }

        /*
        ```
        ИЗМИНЕНИЕ ИМЕНИ ГРУППЫ
        ________________________________________________________
        std::wstring new_name_group = L"name" - новое имя группы
        ```
        */
        void new_name_group(std::wstring new_name_group = L"name")
        {
            /*ВЫВОД СООБЩЕНИЯ НА 2 СЕК*/
            messange_consol_with_delay(L"\nИмя группы "+name_group+L" заменено на "+new_name_group+L"!",2,"green");
            /*ИЗМИНЕНИЕ КОДА СПЕЦИАЛЬНОСТИ*/
            name_group = new_name_group;
        }

        /*
        ```
        ИЗМИНЕНИЕ ФАКУЛЬТЕТА
        _____________________________________________________________
        std::wstring new_faculty_group = L"faculty" - новый факультет
        ```
        */
        void new_faculty_group(std::wstring new_faculty_group = L"faculty")
        {
            /*ВЫВОД СООБЩЕНИЯ НА 2 СЕК*/
            messange_consol_with_delay(L"\nФакультет "+faculty+L" заменен на "+new_faculty_group+L"!",2,"green");
            /*ИЗМИНЕНИЕ ФАКУЛЬТЕТА*/
            faculty = new_faculty_group;
        }

        /*---------------------------------------------ФУНКЦИИ РАБОТЫ СО СТУДЕНТАМИ-----------------------------------------------*/

        /*
        ```
        ИЗМИНЕНИЕ ФАМИЛИИ СТУДЕНТА
        _______________________________________________________________
        int id = 0 - идентификационный номер;
        std::wstring new_surname = L"surname" - новая фамилия студента; 
        ```
        */
        void new_surname_student(int id = 0,std::wstring new_surname = L"surname")
        {
            /*ПОИСК СТУДЕНТА ПО ID*/
            for (size_t cnt = 0; cnt < group.size(); cnt++)
            {
                if (group[cnt].id == id)
                {
                    /*ВЫВОД СООБЩЕНИЯ НА 2 СЕК*/
                    messange_consol_with_delay(L"\nФамилия студента "+group[cnt].surname+L" заменена на "+new_surname+L"!",2,"green");
                    /*ИЗМИНЕНИЕ ФАМИЛИИ*/
                    group[cnt].surname = new_surname; 
                }
            }
        }

        /*
        ```
        ИЗМИНЕНИЕ ИМЕНИ СТУДЕНТА
        _________________________________________________________
        int id = 0 - идентификационный номер;
        std::wstring new_name = L"name" - новое отчество студента;
        ```
        */
        void new_name_student(int id = 0,std::wstring new_name = L"name")
        {
            /*ПОИСК СТУДЕНТА ПО ID*/
            for (size_t cnt = 0; cnt < group.size(); cnt++)
            {
                if (group[cnt].id == id)
                {
                    /*ВЫВОД СООБЩЕНИЯ НА 2 СЕК*/
                    messange_consol_with_delay(L"\nИмя студента "+group[cnt].name+L" заменено на "+new_name+L"!",2,"green");
                    /*ИЗМИНЕНИЕ ИМЕНИ*/
                    group[cnt].name = new_name;
                }
            }     
        }

        /*
        ```
        ИЗМИНЕНИЕ ОТЧЕСТВА СТУДЕНТА
        ________________________________________________________________
        int id = 0 - идентификационный номер;
        int new_father_name  = L"father_name" - новый отчество студента;
        ```
        */
        void new_father_name_student(int id = 0,std::wstring new_father_name = L"father_name")
        {
            /*ПОИСК СТУДЕНТА ПО ID*/
            for (size_t cnt = 0; cnt < group.size(); cnt++)
            {
                if (group[cnt].id == id)
                {     
                    /*ВЫВОД СООБЩЕНИЯ НА 2 СЕК*/  
                    messange_consol_with_delay(L"\nОтчество студента "+group[cnt].father_name+L" заменено на "+new_father_name+L"!",2,"green");
                    /*ИЗМИНЕНИЕ ОТЧЕСТВА*/
                    group[cnt].father_name = new_father_name;   
                }
            }
        }

        /*
        ```
        ИЗМИНЕНИЕ ВОЗРАСТА СТУДЕНТА
        ___
        int id = 0 - идентификационный номер;
        int new_age = 0 - новый возраст студента;
        ```
        */
        void new_age_student(int id = 0,int new_age = 0)
        {
            /*ПОИСК СТУДЕНТА ПО ID*/
            for (size_t cnt = 0; cnt < group.size(); cnt++)
            {
                if (group[cnt].id == id)
                {
                    /*ВЫВОД СООБЩЕНИЯ НА 2 СЕК*/
                    messange_consol_with_delay("\nВозраст студента "+std::to_string(group[cnt].age)+" заменен на "+std::to_string(new_age)+"!",2,"green");
                    /*ИЗМИНЕНИЕ ВОЗРАСТА*/
                    group[cnt].age = new_age;                    
                }
            }
        }

        /*
        ```
        ДОБАВЛЕНИЕ НОВОГО СТУДЕНТА В ГРУППУ
        ___________________________________
        std::wstring name = L"name" - имя;
        std::wstring surname = L"surname" - фамилия;
        std::wstring father_name = L"father_name" - отчество;
        int age = 0 - возраст;
        ```
        */
        void new_student 
        (
            std::wstring name = L"name",
            std::wstring surname = L"surname",
            std::wstring father_name = L"father_name",
            int age = 0
        )
        {
            /*СОЗДАНИЕ НОВОЙ КАРТОЧКИ*/            
            group.push_back(Student(name, surname, father_name, age, back_id));
            /*СМЕЩЕНИЕ ПОСЛЕДНЕГО ID*/
            back_id++;
        }

        /*
        ```
        УДАЛЕНИЕ СТУДЕНТА ИЗ ГРУППЫ
        _____________________________________
        int id = 0 - идентификационный номер;        
        ```
        */
        void delete_student(int id = 0)
        {
            /*ПОИСК СТУДЕНТА ПО ID*/
            for (size_t cnt = 0; cnt < group.size(); cnt++)
            {
                if(group[cnt].id == id)
                {
                    /*ВЫВОД СООБЩЕНИЯ*/
                    messange_consol(L"\nСтудент "+group[cnt].get_initials()+L" id="+std::to_wstring(group[cnt].id)+L" удален!\n",true,true,"green");
                    /*УДАЛЕНИЕ СТУДЕНТА*/
                    group.erase(group.begin()+cnt);;
                    break;
                }
                cnt++;
            }
        }

        /*ВЫВОД СПИСКА СТУДЕНТОВ*/
        void list_students (void)
        {
            size_t found=0;
            /*ОТЧИСТКА ТЕРМИНАЛА*/
            clear_consol();
            /*ПЕРЕБОР ГРУППЫ*/
            for (size_t cnt = 0; cnt < group.size(); cnt++)
            {
                /*ВЫВОД СООБЩЕНИЯ*/
                messange_consol(std::to_wstring(cnt+1)+L" "+group[cnt].get_initials()+L"\tid="+std::to_wstring(group[cnt].id)+L"\n",false,false,"");
                found++;
            }
            /*ВЫВОД СООБЩЕНИЙ О НАЙДЕНОМ КОЛИЧЕСТВЕ СТУДЕНТОВ*/
            if (found>0)    messange_consol("Найдено совпадений: " + std::to_string(found) + "\n",true,false,"green");
            else            messange_consol("Совпадений не найдено!\n",true,false,"red");
        }

        /*
        ```
        ВЫВОД ДАННЫХ О  СТУДЕНТЕ
        _____________________________________
        int id = 0 - идентификационный номер;
        ```
        */
        void get_data_student(int id = 0)
        {
            /*ПОИСК СТУДЕНТА*/
            for (size_t cnt = 0; cnt < group.size(); cnt++)
            {
                if (group[cnt].id == id)
                {
                    /*ВЫВОД СООБЩЕНИЯ*/
                    messange_consol(L"Фамилия - "+group[cnt].surname+L"\nИмя - "+group[cnt].name+L"\nОтчество - "+group[cnt].father_name+L"\nВозраст - "+std::to_wstring(group[cnt].age)+L"\nid="+std::to_wstring(group[cnt].id)+L"\n");
                    break;
                }
            }
        }

        /*
        ```
        ПОИСК СТУДЕНТА ПО ФАМИЛИИ
        ____________________________________________
        std::wstring surname = L"surname" - фамилия;
        ```
        */
        void search_student_to_surname(std::wstring surname = L"surname")
        {
            /*ИНИЦИАЛИЗАЦИЯ ПЕРЕМЕННЫХ*/
            size_t cnt = 0,found=0;
            
            /*ПОИСК СТУДЕНТОВ*/
            while (cnt < group.size())
            {
                if (group[cnt].surname == surname)
                {
                    /*ВЫВОД СООБЩЕНИЯ*/
                    messange_consol(std::to_wstring(found+1)+L" "+group[cnt].get_initials()+L"\n\tid="+std::to_wstring(group[cnt].id)+L"\n",false,false,"");
                    found++;    
                }
                cnt++;
            }
            /*ВЫВОД СООБЩЕНИЙ О НАЙДЕНОМ КОЛИЧЕСТВЕ СТУДЕНТОВ*/
            if (found>0)    messange_consol("Найдено совпадений: " + std::to_string(found)+"\n",true,false,"green");
            else            messange_consol("Совпадений не найдено!\n",true,false,"red");
        }

        /*--------------------------------------------------СИСТЕМНЫЕ ФУНКЦИИ-----------------------------------------------------*/

        /*ЗАВЕРШЕНИЕ РАБОТЫ*/
        void completion_work(int exit_code = 1)
        {
            /*ВЫВОД СООБЩЕНИЯ*/
            messange_consol_with_delay("Завершение работы!",2,"yellow");
            /*ЗАВЕРШЕНИЕ ПРОГРАММЫ*/
            exit(exit_code);
        }

        /*--------------------------------------------------КОНСОЛЬНАЯ ГРАФИКА----------------------------------------------------*/
        
        /*
        ```
        СТРАНИЦА ПОДТВЕРЖДЕНИЯ
        ________________________________________________________________
        std::string messange = "ПОДТВЕРДИТЬ!!!\nY-да/N-нет" - сообщение;
        ```
        */
        bool page_confirm_edit(std::string messange = "ПОДТВЕРДИТЬ!!!\nY-да/N-нет\n->")
        {
            /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
            std::string tmp_string;
            /*ВЫВОД СООБЩЕНИЯ*/
            messange_consol(messange,false);
            std::cin >> tmp_string;
            /*ВОЗВРАТ РЕЗУЛЬТАТА*/
            if ((tmp_string=="Y")||(tmp_string=="y")) return true;
            else return false;         
        }

        /*СТРАНИЦА СОЗДАНИЯ НОВОЙ ГРУППЫ*/
        void new_groyp_page(void)
        {
            /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
            std::wstring tmp_wstring;
            /*ВЫВОД СООБЩЕНИЯ НАЗВАНИЕ СТРАНИЦЫ*/
            messange_consol_with_delay("Создание новой группы\n",2,"");
            /*СОЗДАНИЕ ФАКУЛЬТЕТА*/
            messange_consol("Факультет\n->",false);
            std::wcin >> tmp_wstring;
            new_faculty_group(tmp_wstring);
            /*СОЗДАНИЕ ИМЕНИ ГРУППЫ*/
            messange_consol("Имя группы\n->",false);
            std::wcin >> tmp_wstring;
            new_name_group(tmp_wstring);
            /*СОЗДАНИЕ КОДА СПЕЦИАЛЬНОСТИ*/
            messange_consol("Код специальности\n->",false);
            std::wcin >> tmp_wstring;
            new_specialty_code(tmp_wstring);
            /*ВЫВОД ТЕКУЩИХ ДАННЫХ ГРУППЫ*/
            messange_consol(L"\nСоздана группа "+faculty+L" "+name_group+L" "+specialty_code+L"!\n",true,true,"green");
        }

        /*ГЛАВНАЯ СТРАНИЦА*/
        void main_page(void)
        {
            /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
            int tmp_int = 100;
            /*ВЫВОД МЕНЮ*/
            messange_consol("ВЫБОР ОПЕРАЦИИ:\n0.Завершение работы\n1.Редактирование группы\n2.Добавление студента\n3.Удаление студента\n4.Вывод списка студентов\n5.Просмотр данных о студенте\n6.Редактирование студента\n7.Поиск студента по фамилии\n->",false);
            std::cin >> tmp_int;
            /*ВЫБОР ОПЕРАЦИИ*/
            switch (tmp_int)
            {
            case 0:
                completion_work();
                break;
            case 1:
                edit_group();
                break; 
            case 2:
                new_student_page();
                break;  
            case 3:
                delete_student_page();
                break;
            case 4:
                list_students();
                main_page();
                break;
            case 5:
                get_data_student_page();
                break;
            case 6:
                edit_student_page();
                break;
            case 7:
                search_student_to_surname_page();
                break;
            default:
                main_page();
                break;
            }
        }

        /*СТРАНИЦА РЕДАКТИРОВАНИЯ ГРУППЫ*/ 
        void edit_group(void)
        {
            /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
            int tmp_int = 100;
            std::wstring tmp_wstring;
            /*ВЫВОД МЕНЮ*/
            messange_consol("ИЗМЕНЕНИЕ ДАННЫХ ГРУППЫ:\n0.Назад\n1.Изминение факультета\n2.Изминение имени группы\n3.Изминение кода специальности\n->",false);
            std::cin >> tmp_int;
            /*ВЫБОР ОПЕРАЦИИ*/
            switch (tmp_int)
            {
            case 0:
                main_page();
                break;
            case 1:
                if(page_confirm_edit("ПОДТВЕРДИТЬ ИЗМИНЕНИЕ ФАКУЛЬТЕТА!!!\nY-да/N-нет\n->"))
                {
                    messange_consol("НОВЫЙ ФАКУЛЬТЕТ\n->",false);
                    std::wcin >> tmp_wstring;
                    new_faculty_group(tmp_wstring);
                }
                edit_group();
                break;
            case 2:
                if(page_confirm_edit("ПОДТВЕРДИТЬ ИЗМИНЕНИЕ ИМЕНИ ГРУППЫ!!!\nY-да/N-нет\n->")) 
                {
                    messange_consol("НОВОЕ ИМЯ ГРУППЫ\n->",false);
                    std::wcin >> tmp_wstring;
                    new_name_group(tmp_wstring);
                }
                edit_group();
                break;
            case 3:
                if(page_confirm_edit("ПОДТВЕРДИТЬ ИЗМИНЕНИЕ КОДА СПЕЦИАЛЬНОСТИ!!!\nY-да/N-нет\n->")) 
                {
                    messange_consol("НОВЫЙ КОДА СПЕЦИАЛЬНОСТИ\n->",false);
                    std::wcin >> tmp_wstring;
                    new_specialty_code(tmp_wstring);
                }
                edit_group();
                break;
            default:
                edit_group();
                break;
            }
        }

        /*СТРАНИЦА ДОБАВЛЕНИЯ СТУДЕНТА*/
        void new_student_page(void)
        {
            if(page_confirm_edit("ПОДТВЕРДИТЬ ДОБАВЛЕНИЕ СТУДЕНТА!!!\nY-да/N-нет\n->"))
            {
                /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
                std::wstring name,father_name,surname;
                int age;
                /*ВВОД ДАННЫХ О СТУДЕНТЕ*/
                messange_consol("ФАМИЛИЯ\n->",false);
                std::wcin >> surname;
                messange_consol("ИМЯ\n->",false);
                std::wcin >> name;
                messange_consol("ОТЧЕСТВО\n->",false);
                std::wcin >> father_name;
                messange_consol("ВОЗРАСТ\n->",false);
                std::cin  >> age;
                /*СОЗДАНИЕ КАРТОЧКИ*/
                new_student(name,surname,father_name,age);
            }
            main_page();
        }

        /*СТРАНИЦА УДАЛЕНИЯ СТУДЕНТА*/
        void delete_student_page(void)
        {
            /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
            int id;
            /*ВВОД ID СТУДЕНТА*/
            messange_consol("УДАЛЕНИЕ СТУДЕНТА \nid=",false);
            std::cin  >> id;
            /*ПРОСМОТР ДАННЫХ О СТУДЕНТЕ*/
            get_data_student(id);
            /*ПОДТВЕРЖДЕНИЕ И УДАЛЕНИЕ*/
            if(page_confirm_edit("ПОДТВЕРДИТЬ УДАЛЕНИЕ СТУДЕНТА!!!\nY-да/N-нет\n->"))
            {
                delete_student(id);
            }
            main_page();
        }

        /*ПРОСМОТР ДАННЫХ О СТУДЕНТЕ*/
        void get_data_student_page(void)
        {
            /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
            int id;
            /*ВВОД ID СТУДЕНТА*/
            messange_consol("ПРОСМОТР СТУДЕНТА \nid=",false);
            std::cin  >> id;
            /*ПРОСМОТР СПИСКА СТУДЕНТОВ*/
            get_data_student(id);
            main_page();
        }

        /*РЕДАКТИРОВАНИЕ ДАННЫХ О СТУДЕНТЕ*/
        void edit_student_page(void)
        {
            /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
            int tmp_int = 100,id;
            std::wstring tmp_wstring;
            /*ВЫВОД МЕНЮ*/
            messange_consol("ИЗМЕНЕНИЕ ДАННЫХ ГРУППЫ:\n0.Назад\n1.Изминение фамилии\n2.Изминение отчества\n3.Изминение имени\n4.Изминение возраста\n->",false);
            std::cin >> tmp_int;
            /*ВЫБОР РЕЖИМА*/
            switch (tmp_int)
            {
            case 0:
                main_page();
                break;
            case 1:
                messange_consol("ПОИСК СТУДЕНТА\nID=",false);
                std::cin >> id;
                get_data_student(id);
                if(page_confirm_edit("ПОДТВЕРДИТЬ ИЗМИНЕНИЕ ФАМИЛИИ СТУДЕНТА!!!\nY-да/N-нет\n->"))
                {
                    messange_consol("Новая фамилия: ",false);
                    std::wcin >> tmp_wstring;
                    new_surname_student(id,tmp_wstring);
                }
                edit_student_page();
                break;
            case 2:
                messange_consol("ПОИСК СТУДЕНТА\nID=",false);
                std::cin >> id;
                get_data_student(id);
                if(page_confirm_edit("ПОДТВЕРДИТЬ ИЗМИНЕНИЕ ОТЧЕСТВА СТУДЕНТА!!!\nY-да/N-нет\n->"))
                {
                    messange_consol("Новое отчество: ",false);
                    std::wcin >> tmp_wstring;
                    new_father_name_student(id,tmp_wstring);
                }
                edit_student_page();
                break;
            case 3:
                messange_consol("ПОИСК СТУДЕНТА\nID=",false);
                std::cin >> id;
                get_data_student(id);
                if(page_confirm_edit("ПОДТВЕРДИТЬ ИЗМИНЕНИЕ ИМЕНИ СТУДЕНТА!!!\nY-да/N-нет\n->"))
                {
                    messange_consol("Новое имя: ",false);
                    std::wcin >> tmp_wstring;
                    new_name_student(id,tmp_wstring);
                }
                edit_student_page();
                break;
            case 4:
                messange_consol("ПОИСК СТУДЕНТА\nID=",false);
                std::cin >> id;
                get_data_student(id);
                if(page_confirm_edit("ПОДТВЕРДИТЬ ИЗМИНЕНИЕ ВОЗРАСТА СТУДЕНТА!!!\nY-да/N-нет\n->"))
                {
                    tmp_int=0;
                    messange_consol("Новый возраст: ",false);
                    std::cin >> tmp_int;
                    new_age_student(id,tmp_int);
                }
                edit_student_page();
                break;
            default:
                edit_student_page();
            }
        }
    
        /*ПОИСК СТУДЕНТА ПО ФАМИЛИИ*/
        void search_student_to_surname_page (void)
        {
            /*ОБЬЯВЛЕНИЕ ПЕРЕМЕННЫХ*/
            std::wstring tmp_wstring;
            /*ВВОД ФАМИЛИИ*/
            messange_consol("ПОИСК СТУДЕНТА\nФамилия: ",false);
            std::wcin >> tmp_wstring;
            /*ПОИСК ПО ФАМИЛИИ*/
            search_student_to_surname(tmp_wstring);
            main_page();       
        }

};



/*--------------------------------------------------------------MAIN--------------------------------------------------------------*/
int main (void)
{
    /*КОНФИГУРАЦИЯ I/O*/
    console_config();
    /*ИНИЦИАЛИЗАЦИЯ КЛАССА СТУДЕНТ И ВЫЗОВ ГЛАВНОГО ЦИКЛА*/
    class StudentsGroup group;
    group.main();
    /*ВЫХОД*/
    exit(0);
}
