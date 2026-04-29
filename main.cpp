int run_menu();   // defined in Menu/src/main.cpp
void run_level1(); // defined in gameloop.cpp

int main() {
    while (true) {
        int sel = run_menu();
        if (sel == 4) break;                       // QUIT
        if (sel == 0 || sel == 1 || sel == 2)     // NEW GAME / CONTINUE / LEVELS
            run_level1();
    }
    return 0;
}
