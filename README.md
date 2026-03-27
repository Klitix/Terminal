# Terminal
Как собрать: make 
Как запустить: ./Terminal
Команды: help, exit, ls, cd, cat, touch, mkdir, rm, restore, mv, edit

Авторитативные решения:
1) Скрытность определяется внутри Entry 
2) Фильтрация скрытых файлов просоходит в Terminal
3) Поиск сущности по имени реализован в Terminal - через перебор cwd->getChildren()
4) cwd релизован через Directory* cwd и std::vector<Directory*> path для хранения пути.
5) Переход между директориями через добавление и удаление директорий в path
