#include <ncurses.h>
#include <stdint.h>
#include <stdio.h>

WINDOW *createWindow(int height, int width, int startY, int startX);
void destroyWindow(WINDOW *localWin);

int ncpus() {
  FILE *cmd = popen("nproc", "r");
  char buff[8];
  unsigned int cpus;
  int n;

  if ((n = fread(buff, 1, sizeof(buff) - 1, cmd)) < 0) {
    return -1;
  }

  buff[n] = '\0';

  sscanf(buff, "%u", &cpus);

  pclose(cmd);
  return cpus;
}

int main(void) {
  WINDOW *win;
  int startX, startY, width, height, ch;

  initscr();
  noecho();
  cbreak();

  int nprocs = ncpus();

  height = 3;
  width = 10;
  startY = (LINES - height) / 2;
  startX = (COLS - width) / 2;

  keypad(stdscr, TRUE);
  curs_set(0);
  refresh();
  win = createWindow(height, width, startY, startX);
  printw("Your machine has %d cpus\n", nprocs);

  refresh();
  getch();
  endwin();

  return 0;
}

WINDOW *createWindow(int height, int width, int startY, int startX) {
  WINDOW *localWin;
  localWin = newwin(height, width, startY, startX);
  wrefresh(localWin);
  return localWin;
}

void destroyWindow(WINDOW *localWin) {

  wrefresh(localWin);
  delwin(localWin);
}
