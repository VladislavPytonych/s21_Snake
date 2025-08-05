#include "tetris.h"

funcPointer FSM_Mtx[STATES_COUNT][SIGNALS_COUNT] = {
    {GameStart, NULL, CleanVals, NULL, NULL, NULL, NULL, NULL},
    {NULL, GamePause, CleanVals, LeftMv, RightMv, NULL, DownMv, RotationMv},
    {GameStart, NULL, CleanVals, NULL, NULL, NULL, NULL, NULL},
};

int figures[FIGURES_COUNT][8] = {
    {0, -1, 0, 0, 0, 1, 0, 2},   {-1, -1, 0, -1, 0, 0, 0, 1},
    {0, -1, 0, 0, 0, 1, -1, 1},  {-1, 0, -1, 1, 0, 0, 0, 1},
    {0, -1, 0, 0, -1, 0, -1, 1}, {0, -1, 0, 0, -1, 0, 0, 1},
    {-1, -1, -1, 0, 0, 0, 0, 1},
};

void userInput(UserAction_t action, bool hold) {
  if (hold) printf(" ");
  GameVals_t *Vals = UpdVals(NULL);
  GameState_t state = Vals->state;
  funcPointer func = FSM_Mtx[state][action];
  if (func) func(Vals);
}

GameInfo_t UpdPrsntState(void) {
  GameVals_t *Vals = UpdVals(NULL);
  FigureMvDown(Vals);
  return *Vals->data;
}

GameVals_t *UpdVals(GameVals_t *Vals) {
  static GameVals_t *data;
  if (Vals != NULL) data = Vals;
  return data;
}

void SetVals(GameVals_t *Vals) {
  Vals->data->field = MemAllocate(FIELD_HEIGHT, FIELD_WIDTH);
  UpdField(Vals);
  Vals->data->next = MemAllocate(FIGURE_HEIGHT, FIGURE_WIDTH);
  Vals->data->score = 0;

  FILE *fp = fopen(DATAFILE_PATH, "r");
  if (!fp) {
    Vals->data->high_score = 0;
    fp = fopen(DATAFILE_PATH, "w");
    fprintf(fp, "0\n");
  } else {
    int highScore;
    fscanf(fp, "%d\n", &highScore);
    Vals->data->high_score = highScore;
  }
  fclose(fp);

  Vals->data->level = LEVEL_MIN;
  Vals->data->speed = SPEED_MIN;
  Vals->data->pause = 0;
  Vals->figure->typeNext = GenRndFigure(Vals->data->next);
  Vals->state = START;
  Vals->isActive = true;
}

void UpdField(GameVals_t *Vals) {
  for (int row = 0; row < FIELD_HEIGHT; row++)
    for (int col = 0; col < FIELD_WIDTH; col++)
      Vals->data->field[row][col] =
          (row > FIELD_HEIGHT - BORDER_SIZE - 1 || col < BORDER_SIZE ||
           col > FIELD_WIDTH - BORDER_SIZE - 1)
              ? 1
              : 0;
}

void CleanVals(GameVals_t *Vals) {
  if (Vals->data->field) {
    for (size_t rowIdx = 0; rowIdx < FIELD_HEIGHT; rowIdx++) {
      free(Vals->data->field[rowIdx]);
      Vals->data->field[rowIdx] = NULL;
    }
    free(Vals->data->field);
    Vals->data->field = NULL;
  }

  if (Vals->data->next) {
    for (size_t rowIdx = 0; rowIdx < FIGURE_HEIGHT; rowIdx++) {
      free(Vals->data->next[rowIdx]);
      Vals->data->next[rowIdx] = NULL;
    }
    free(Vals->data->next);
    Vals->data->next = NULL;
  }

  Vals->state = GAMEOVER;
  Vals->isActive = false;
}

int GenRndFigure(int **next) {
  int type = rand() % FIGURES_COUNT;

  for (int row = 0; row < FIGURE_HEIGHT; row++)
    for (int col = 0; col < FIGURE_WIDTH; col++) next[row][col] = 0;

  for (int i = 1; i < 8; i += 2)
    next[figures[type][i - 1] + 1][figures[type][i] + 1] = type + 1;

  return type;
}

void GameStart(GameVals_t *Vals) {
  UpdField(Vals);
  FILE *fp = fopen(DATAFILE_PATH, "r");
  int highScore;
  fscanf(fp, "%d\n", &highScore);
  Vals->data->high_score = highScore;
  fclose(fp);
  Vals->data->score = 0;
  Vals->data->level = LEVEL_MIN;
  Vals->data->speed = SPEED_MIN;
  Vals->state = GAME;
  BornFigure(Vals);
}

void BornFigure(GameVals_t *Vals) {
  Vals->figure->type = Vals->figure->typeNext;
  Vals->figure->x = FIELD_WIDTH / 2;
  Vals->figure->y = 2;
  Vals->figure->rotation = 0;
  Vals->figure->typeNext = GenRndFigure(Vals->data->next);
  FigureAdd(Vals);
}

void FigureAdd(GameVals_t *Vals) {
  int y = Vals->figure->y;
  int x = Vals->figure->x;
  int type = Vals->figure->type;
  int rotation = Vals->figure->rotation;

  for (int i = 1; i < 8; i += 2) {
    int xx = (int)round(figures[type][i] * cos(PI_2 * rotation) +
                        figures[type][i - 1] * sin(PI_2 * rotation));
    int yy = (int)round(-figures[type][i] * sin(PI_2 * rotation) +
                        figures[type][i - 1] * cos(PI_2 * rotation));
    Vals->data->field[yy + y][xx + x] = type + 1;
  }
}

bool FigureInFrames(GameVals_t *Vals) {
  int y = Vals->figure->y;
  int x = Vals->figure->x;
  int type = Vals->figure->type;
  int rotation = Vals->figure->rotation;

  bool NoCollision = true;
  for (int i = 1; i < 8 && NoCollision; i += 2) {
    int xx = (int)round(figures[type][i] * cos(PI_2 * rotation) +
                        figures[type][i - 1] * sin(PI_2 * rotation));
    int yy = (int)round(-figures[type][i] * sin(PI_2 * rotation) +
                        figures[type][i - 1] * cos(PI_2 * rotation));
    if (Vals->data->field[yy + y][xx + x]) NoCollision = false;
  }

  return NoCollision;
}

void ClearFigure(GameVals_t *Vals) {
  int y = Vals->figure->y;
  int x = Vals->figure->x;
  int type = Vals->figure->type;
  int rotation = Vals->figure->rotation;

  for (int i = 1; i < 8; i += 2) {
    int xx = (int)round(figures[type][i] * cos(PI_2 * rotation) +
                        figures[type][i - 1] * sin(PI_2 * rotation));
    int yy = (int)round(-figures[type][i] * sin(PI_2 * rotation) +
                        figures[type][i - 1] * cos(PI_2 * rotation));
    Vals->data->field[yy + y][xx + x] = 0;
  }
}

void FigureMvDown(GameVals_t *Vals) {
  ClearFigure(Vals);
  Vals->figure->y++;
  bool canFigureMvDown = FigureInFrames(Vals);

  if (!canFigureMvDown) Vals->figure->y--;

  FigureAdd(Vals);

  if (!canFigureMvDown) CheckRow(Vals);
}

void CheckRow(GameVals_t *Vals) {
  int rows = 0;
  for (int row = FIELD_HEIGHT - BORDER_SIZE - 1; row > 2; row--) {
    int rowBlocks;
    bool cycle = true;
    while (cycle) {
      rowBlocks = 0;
      for (int col = 3; col < FIELD_WIDTH - 3; col++)
        if (Vals->data->field[row][col]) rowBlocks++;

      if (rowBlocks == FIELD_WIDTH - 6) {
        rows++;
        for (int i = row; i > 1; i--)
          for (int col = BORDER_SIZE; col < FIELD_WIDTH - BORDER_SIZE; col++)
            Vals->data->field[i][col] = Vals->data->field[i - 1][col];
      } else
        cycle = false;
    }
  }

  if (rows == 1)
    Vals->data->score += SCORE_ROWS_1;
  else if (rows == 2)
    Vals->data->score += SCORE_ROWS_2;
  else if (rows == 3)
    Vals->data->score += SCORE_ROWS_3;
  else if (rows >= 4)
    Vals->data->score += SCORE_ROWS_4;

  if (Vals->data->score > Vals->data->high_score) {
    Vals->data->high_score = Vals->data->score;
    FILE *fp = fopen(DATAFILE_PATH, "w");
    fprintf(fp, "%d\n", Vals->data->high_score);
    fclose(fp);
  }

  Vals->data->level = Vals->data->score / LEVEL_TRESHOLD + 1 <= LEVEL_MAX
                          ? Vals->data->score / LEVEL_TRESHOLD + 1
                          : LEVEL_MAX;
  Vals->data->speed = Vals->data->level;

  BornFigure(Vals);
  ClearFigure(Vals);
  Vals->figure->y++;
  bool canFigureMvDown = FigureInFrames(Vals);

  if (!canFigureMvDown) {
    Vals->figure->y--;
    Vals->state = GAMEOVER;
  }

  FigureAdd(Vals);
}

void LeftMv(GameVals_t *Vals) {
  if (!Vals->data->pause) {
    ClearFigure(Vals);
    Vals->figure->x--;
    bool canMove = FigureInFrames(Vals);

    if (!canMove) Vals->figure->x++;

    FigureAdd(Vals);
  }
}

void RightMv(GameVals_t *Vals) {
  if (!Vals->data->pause) {
    ClearFigure(Vals);
    Vals->figure->x++;
    bool canMove = FigureInFrames(Vals);

    if (!canMove) Vals->figure->x--;

    FigureAdd(Vals);
  }
}

void DownMv(GameVals_t *Vals) {
  if (!Vals->data->pause) {
    ClearFigure(Vals);
    bool canMove = true;
    while (canMove) {
      Vals->figure->y++;
      canMove = FigureInFrames(Vals);

      if (!canMove) Vals->figure->y--;
    }

    FigureAdd(Vals);
    CheckRow(Vals);
  }
}

void RotationMv(GameVals_t *Vals) {
  if (!Vals->data->pause) {
    ClearFigure(Vals);
    Vals->figure->rotation = Vals->figure->rotation + 1 <= ROTATION_MAX
                                 ? Vals->figure->rotation + 1
                                 : ROTATION_MIN;
    bool canRotationMv = FigureInFrames(Vals);

    if (!canRotationMv)
      Vals->figure->rotation = Vals->figure->rotation - 1 >= ROTATION_MIN
                                   ? Vals->figure->rotation - 1
                                   : ROTATION_MAX;

    FigureAdd(Vals);
  }
}

void GamePause(GameVals_t *Vals) { Vals->data->pause = !Vals->data->pause; }

int **MemAllocate(int nRows, int nCols) {
  int **arr = (int **)calloc(nRows, sizeof(int *));
  for (size_t rowIdx = 0; rowIdx < (size_t)nRows; rowIdx++)
    arr[rowIdx] = (int *)calloc(nCols, sizeof(int));
  return arr;
}
