#ifndef S21_TETRIS_H
#define S21_TETRIS_H

#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI_2 1.57079632679489661923

#define FIELD_HEIGHT 26
#define FIELD_WIDTH 16
#define BORDER_SIZE 3
#define FIGURE_HEIGHT 2
#define FIGURE_WIDTH 4
#define PIXEL_EMPTY 0

#define STATES_COUNT 3
#define SIGNALS_COUNT 8
#define FIGURES_COUNT 7

#define DATAFILE_PATH "./data"

#define LEVEL_MIN 1
#define LEVEL_MAX 10
#define SPEED_MIN 1
#define SPEED_MAX 10
#define LEVEL_TRESHOLD 600

#define SCORE_ROWS_1 100
#define SCORE_ROWS_2 300
#define SCORE_ROWS_3 700
#define SCORE_ROWS_4 1500

#define ROTATION_MIN 0
#define ROTATION_MAX 3

typedef enum {
  START = 0,
  GAME,
  GAMEOVER,
} GameState_t;

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action,
} UserAction_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

typedef struct {
  int typeNext;
  int type;
  int rotation;
  int x;
  int y;
} Figure_t;

typedef struct {
  GameInfo_t *data;
  GameState_t state;
  bool isActive;
  Figure_t *figure;
} GameVals_t;

void userInput(UserAction_t action, bool hold);
GameInfo_t UpdPrsntState(void);
typedef void (*funcPointer)(GameVals_t *Vals);
GameVals_t *UpdVals(GameVals_t *Vals);
void SetVals(GameVals_t *Vals);
void CleanVals(GameVals_t *Vals);
void UpdField(GameVals_t *Vals);
void GameStart(GameVals_t *Vals);
int GenRndFigure(int **next);
void BornFigure(GameVals_t *Vals);
void LeftMv(GameVals_t *Vals);
void RightMv(GameVals_t *Vals);
void RotationMv(GameVals_t *Vals);
void DownMv(GameVals_t *Vals);
void FigureMvDown(GameVals_t *Vals);
void CheckRow(GameVals_t *Vals);
void GamePause(GameVals_t *Vals);
void FigureAdd(GameVals_t *Vals);
bool FigureInFrames(GameVals_t *Vals);
void ClearFigure(GameVals_t *Vals);
int **MemAllocate(int nRows, int nCols);

#endif
