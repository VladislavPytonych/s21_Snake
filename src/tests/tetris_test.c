#include "tetris_cli_test.h"

// userInput

// UpdPrsntState
START_TEST(tc_ok_1) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  UpdVals(&Vals);
  BornFigure(&Vals);
  GameInfo_t dataCheck = UpdPrsntState();

  ck_assert_ptr_eq(Vals.data->field, dataCheck.field);
  ck_assert_ptr_eq(Vals.data->next, dataCheck.next);
  ck_assert_int_eq(Vals.data->high_score, dataCheck.high_score);
  ck_assert_int_eq(Vals.data->score, dataCheck.score);
  ck_assert_int_eq(Vals.data->level, dataCheck.level);
  ck_assert_int_eq(Vals.data->pause, dataCheck.pause);
  ck_assert_int_eq(Vals.data->speed, dataCheck.speed);
  CleanVals(&Vals);
}
END_TEST

// UpdVals
START_TEST(tc_ok_2) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  GameVals_t *ValsCheck1 = UpdVals(&Vals);
  GameVals_t *ValsCheck2 = UpdVals(NULL);

  ck_assert_ptr_eq(&Vals, ValsCheck1);
  ck_assert_ptr_eq(&Vals, ValsCheck2);
  CleanVals(&Vals);
}
END_TEST

// SetVals
START_TEST(tc_ok_3) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);

  ck_assert_int_eq(Vals.data->score, 0);
  ck_assert_int_eq(Vals.data->level, 1);
  ck_assert_int_eq(Vals.data->speed, 1);
  ck_assert_int_eq(Vals.data->pause, 0);
  ck_assert_int_ge(Vals.figure->typeNext, 0);
  ck_assert_int_le(Vals.figure->typeNext, 6);
  ck_assert_int_eq(Vals.state, START);
  ck_assert_int_eq(Vals.isActive, true);
  CleanVals(&Vals);
}
END_TEST

// CleanVals
START_TEST(tc_ok_4) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  CleanVals(&Vals);

  ck_assert_ptr_null(Vals.data->field);
  ck_assert_ptr_null(Vals.data->next);
  ck_assert_int_eq(Vals.state, GAMEOVER);
  ck_assert_int_eq(Vals.isActive, false);
}
END_TEST

START_TEST(tc_ok_5) {
  GameVals_t Vals;
  GameInfo_t data;
  Vals.data = &data;
  Vals.data->field = NULL;
  Vals.data->next = NULL;

  CleanVals(&Vals);

  ck_assert_ptr_null(Vals.data->field);
  ck_assert_ptr_null(Vals.data->next);
  ck_assert_int_eq(Vals.state, GAMEOVER);
  ck_assert_int_eq(Vals.isActive, false);
}
END_TEST

// UpdField
START_TEST(tc_ok_6) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  GameStart(&Vals);

  ck_assert_int_eq(Vals.data->score, 0);
  ck_assert_int_eq(Vals.data->level, 1);
  ck_assert_int_eq(Vals.data->speed, 1);
  ck_assert_int_eq(Vals.state, GAME);
  ck_assert_int_eq(Vals.isActive, true);
  CleanVals(&Vals);
}
END_TEST

// GameStart
START_TEST(tc_ok_7) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.data->field[FIELD_HEIGHT / 2][FIELD_WIDTH / 2] = 1;
  UpdField(&Vals);

  bool isFieldEqual = true;
  for (int row = 0; row < FIELD_HEIGHT && isFieldEqual; row++)
    for (int col = 0; col < FIELD_WIDTH && isFieldEqual; col++) {
      int checkValue = (row > 22 || col < 3 || col > 12) ? 1 : 0;
      isFieldEqual = Vals.data->field[row][col] == checkValue;
    }
  ck_assert_int_eq(isFieldEqual, true);
  CleanVals(&Vals);
}
END_TEST

// GenRndFigure
START_TEST(tc_ok_8) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->typeNext = GenRndFigure(Vals.data->next);

  ck_assert_int_ge(Vals.figure->typeNext, 0);
  ck_assert_int_le(Vals.figure->typeNext, 6);
  CleanVals(&Vals);
}
END_TEST

// BornFigure
START_TEST(tc_ok_9) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->typeNext = 0;
  BornFigure(&Vals);

  ck_assert_int_eq(Vals.figure->type, 0);
  ck_assert_int_eq(Vals.figure->y, 2);
  ck_assert_int_eq(Vals.figure->x, FIELD_WIDTH / 2);
  ck_assert_int_eq(Vals.figure->rotation, 0);
  CleanVals(&Vals);
}
END_TEST

// LeftMv
START_TEST(tc_ok_10) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  int previousX = Vals.figure->x;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  LeftMv(&Vals);

  ck_assert_int_ne(Vals.figure->x, previousX);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_11) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  int previousX = Vals.figure->x;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  Vals.data->pause = 1;
  LeftMv(&Vals);

  ck_assert_int_eq(Vals.figure->x, previousX);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_12) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = 4;
  int previousX = Vals.figure->x;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  LeftMv(&Vals);

  ck_assert_int_eq(Vals.figure->x, previousX);
  CleanVals(&Vals);
}
END_TEST

// RightMv
START_TEST(tc_ok_13) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  int previousX = Vals.figure->x;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  RightMv(&Vals);

  ck_assert_int_ne(Vals.figure->x, previousX);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_14) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  int previousX = Vals.figure->x;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  Vals.data->pause = 1;
  RightMv(&Vals);

  ck_assert_int_eq(Vals.figure->x, previousX);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_15) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH - 6;
  int previousX = Vals.figure->x;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  RightMv(&Vals);

  ck_assert_int_eq(Vals.figure->x, previousX);
  CleanVals(&Vals);
}
END_TEST

// RotationMv
START_TEST(tc_ok_16) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  Vals.figure->rotation = 0;
  Vals.figure->type = 0;  // I figure
  int previousRotation = Vals.figure->rotation;
  RotationMv(&Vals);

  ck_assert_int_ne(Vals.figure->rotation, previousRotation);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_17) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  int previousRotation = Vals.figure->rotation;
  Vals.data->pause = 1;
  RotationMv(&Vals);

  ck_assert_int_eq(Vals.figure->rotation, previousRotation);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_18) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH - 3;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  int previousRotation = Vals.figure->rotation;
  RotationMv(&Vals);

  ck_assert_int_eq(Vals.figure->rotation, previousRotation);
  CleanVals(&Vals);
}
END_TEST

// DownMv
START_TEST(tc_ok_19) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  int previousY = Vals.figure->y;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  DownMv(&Vals);

  bool isFieldEqual = true;
  isFieldEqual = Vals.data->field[Vals.figure->y][previousY] == 0;
  isFieldEqual = Vals.data->field[Vals.figure->y][previousY] == 0;
  isFieldEqual = Vals.data->field[Vals.figure->y][previousY] == 0;
  isFieldEqual = Vals.data->field[Vals.figure->y][previousY] == 0;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2 - 1] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2 + 1] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2 + 2] == 1;
  ck_assert_int_eq(isFieldEqual, true);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_20) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  Vals.data->pause = 1;
  DownMv(&Vals);

  bool isFieldEqual = true;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT / 2][FIELD_HEIGHT / 2 - 1] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT / 2][FIELD_HEIGHT / 2] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT / 2][FIELD_HEIGHT / 2 + 1] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT / 2][FIELD_HEIGHT / 2 + 2] == 1;
  ck_assert_int_eq(isFieldEqual, true);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_21) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT - 4;
  Vals.figure->x = FIELD_WIDTH / 2;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  int previousY = Vals.figure->y;
  DownMv(&Vals);

  bool isFieldEqual = true;
  isFieldEqual = Vals.data->field[previousY][Vals.figure->x] == 1;
  isFieldEqual = Vals.data->field[previousY][Vals.figure->x] == 1;
  isFieldEqual = Vals.data->field[previousY][Vals.figure->x] == 1;
  isFieldEqual = Vals.data->field[previousY][Vals.figure->x] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2 - 1] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2 + 1] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2 + 2] == 1;
  ck_assert_int_eq(isFieldEqual, true);
  CleanVals(&Vals);
}
END_TEST

// FigureMvDown
START_TEST(tc_ok_22) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  int previousY = Vals.figure->y;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  FigureMvDown(&Vals);

  ck_assert_int_ne(Vals.figure->y, previousY);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_23) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT - 4;
  Vals.figure->x = FIELD_WIDTH / 2;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  int previousY = Vals.figure->y;
  FigureMvDown(&Vals);

  bool isFieldEqual = true;
  isFieldEqual = Vals.data->field[previousY][Vals.figure->x] == 1;
  isFieldEqual = Vals.data->field[previousY][Vals.figure->x] == 1;
  isFieldEqual = Vals.data->field[previousY][Vals.figure->x] == 1;
  isFieldEqual = Vals.data->field[previousY][Vals.figure->x] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2 - 1] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2 + 1] == 1;
  isFieldEqual = Vals.data->field[FIELD_HEIGHT - 4][FIELD_HEIGHT / 2 + 2] == 1;
  ck_assert_int_eq(isFieldEqual, true);
  CleanVals(&Vals);
}
END_TEST

// CheckRow
START_TEST(tc_ok_24) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  for (int col = 0; col < FIELD_WIDTH; col++)
    Vals.data->field[FIELD_HEIGHT - 4][col] = 1;
  CheckRow(&Vals);

  ck_assert_int_eq(Vals.data->score, 100);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_25) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  for (int col = 0; col < FIELD_WIDTH; col++) {
    Vals.data->field[FIELD_HEIGHT - 4][col] = 1;
    Vals.data->field[FIELD_HEIGHT - 5][col] = 1;
  }
  CheckRow(&Vals);

  ck_assert_int_eq(Vals.data->score, 300);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_26) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  for (int col = 0; col < FIELD_WIDTH; col++) {
    Vals.data->field[FIELD_HEIGHT - 4][col] = 1;
    Vals.data->field[FIELD_HEIGHT - 5][col] = 1;
    Vals.data->field[FIELD_HEIGHT - 6][col] = 1;
  }
  CheckRow(&Vals);

  ck_assert_int_eq(Vals.data->score, 700);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_27) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  for (int col = 0; col < FIELD_WIDTH; col++) {
    Vals.data->field[FIELD_HEIGHT - 4][col] = 1;
    Vals.data->field[FIELD_HEIGHT - 5][col] = 1;
    Vals.data->field[FIELD_HEIGHT - 6][col] = 1;
    Vals.data->field[FIELD_HEIGHT - 7][col] = 1;
  }
  CheckRow(&Vals);

  ck_assert_int_eq(Vals.data->score, 1500);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_28) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.data->score = 6000;
  for (int col = 0; col < FIELD_WIDTH; col++) {
    Vals.data->field[FIELD_HEIGHT - 4][col] = 1;
    Vals.data->field[FIELD_HEIGHT - 5][col] = 1;
    Vals.data->field[FIELD_HEIGHT - 6][col] = 1;
    Vals.data->field[FIELD_HEIGHT - 7][col] = 1;
  }
  CheckRow(&Vals);

  ck_assert_int_eq(Vals.data->score, 7500);
  ck_assert_int_eq(Vals.data->level, 10);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_29) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.data->field[3][FIELD_WIDTH / 2] = 1;
  CheckRow(&Vals);

  ck_assert_int_eq(Vals.state, GAMEOVER);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_30) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.data->score = Vals.data->high_score + 100;
  CheckRow(&Vals);

  ck_assert_int_eq(Vals.data->score, Vals.data->high_score);
  CleanVals(&Vals);
}
END_TEST

// FigureAdd
START_TEST(tc_ok_31) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  FigureAdd(&Vals);

  bool isFieldEqual = true;
  isFieldEqual = Vals.data->field[Vals.figure->y][Vals.figure->x - 1] ==
                 Vals.figure->type + 1;
  isFieldEqual =
      Vals.data->field[Vals.figure->y][Vals.figure->x] == Vals.figure->type + 1;
  isFieldEqual = Vals.data->field[Vals.figure->y][Vals.figure->x + 1] ==
                 Vals.figure->type + 1;
  isFieldEqual = Vals.data->field[Vals.figure->y][Vals.figure->x + 2] ==
                 Vals.figure->type + 1;
  ck_assert_int_eq(isFieldEqual, true);
  CleanVals(&Vals);
}
END_TEST

// FigureInFrames
START_TEST(tc_ok_32) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  bool isNotCollide = FigureInFrames(&Vals);

  ck_assert_int_eq(isNotCollide, true);
  CleanVals(&Vals);
}
END_TEST

START_TEST(tc_ok_33) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT - 3;
  Vals.figure->x = FIELD_WIDTH / 2;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  bool isNotCollide = FigureInFrames(&Vals);

  ck_assert_int_eq(isNotCollide, false);
  CleanVals(&Vals);
}
END_TEST

// ClearFigure
START_TEST(tc_ok_34) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  Vals.figure->y = FIELD_HEIGHT / 2;
  Vals.figure->x = FIELD_WIDTH / 2;
  Vals.figure->type = 0;  // I figure
  Vals.figure->rotation = 0;
  ClearFigure(&Vals);

  bool isFieldEqual = true;
  isFieldEqual = Vals.data->field[Vals.figure->y][Vals.figure->x - 1] == 0;
  isFieldEqual = Vals.data->field[Vals.figure->y][Vals.figure->x] == 0;
  isFieldEqual = Vals.data->field[Vals.figure->y][Vals.figure->x + 1] == 0;
  isFieldEqual = Vals.data->field[Vals.figure->y][Vals.figure->x + 2] == 0;
  ck_assert_int_eq(isFieldEqual, true);
  CleanVals(&Vals);
}
END_TEST

// MemAllocate
START_TEST(tc_ok_35) {
  GameVals_t Vals;
  GameInfo_t data;
  data.field = NULL;
  data.next = NULL;
  Vals.data = &data;

  data.field = MemAllocate(FIELD_HEIGHT, FIELD_WIDTH);

  ck_assert_ptr_nonnull(Vals.data->field);
  CleanVals(&Vals);
}
END_TEST

// Pause
START_TEST(tc_ok_36) {
  GameVals_t Vals;
  GameInfo_t data;
  Figure_t figure;
  Vals.data = &data;
  Vals.figure = &figure;

  SetVals(&Vals);
  GamePause(&Vals);

  ck_assert_int_eq(Vals.data->pause, 1);
  CleanVals(&Vals);
}
END_TEST

Suite *tetris_suite() {
  Suite *s = suite_create("tetris");
  TCase *tcases_ok;

  tcases_ok = tcase_create("tetris_ok");
  tcase_add_test(tcases_ok, tc_ok_1);
  tcase_add_test(tcases_ok, tc_ok_2);
  tcase_add_test(tcases_ok, tc_ok_3);
  tcase_add_test(tcases_ok, tc_ok_4);
  tcase_add_test(tcases_ok, tc_ok_5);
  tcase_add_test(tcases_ok, tc_ok_6);
  tcase_add_test(tcases_ok, tc_ok_7);
  tcase_add_test(tcases_ok, tc_ok_8);
  tcase_add_test(tcases_ok, tc_ok_9);
  tcase_add_test(tcases_ok, tc_ok_10);
  tcase_add_test(tcases_ok, tc_ok_11);
  tcase_add_test(tcases_ok, tc_ok_12);
  tcase_add_test(tcases_ok, tc_ok_13);
  tcase_add_test(tcases_ok, tc_ok_14);
  tcase_add_test(tcases_ok, tc_ok_15);
  tcase_add_test(tcases_ok, tc_ok_16);
  tcase_add_test(tcases_ok, tc_ok_17);
  tcase_add_test(tcases_ok, tc_ok_18);
  tcase_add_test(tcases_ok, tc_ok_19);
  tcase_add_test(tcases_ok, tc_ok_20);
  tcase_add_test(tcases_ok, tc_ok_21);
  tcase_add_test(tcases_ok, tc_ok_22);
  tcase_add_test(tcases_ok, tc_ok_23);
  tcase_add_test(tcases_ok, tc_ok_24);
  tcase_add_test(tcases_ok, tc_ok_25);
  tcase_add_test(tcases_ok, tc_ok_26);
  tcase_add_test(tcases_ok, tc_ok_27);
  tcase_add_test(tcases_ok, tc_ok_28);
  tcase_add_test(tcases_ok, tc_ok_29);
  tcase_add_test(tcases_ok, tc_ok_30);
  tcase_add_test(tcases_ok, tc_ok_31);
  tcase_add_test(tcases_ok, tc_ok_32);
  tcase_add_test(tcases_ok, tc_ok_33);
  tcase_add_test(tcases_ok, tc_ok_34);
  tcase_add_test(tcases_ok, tc_ok_35);
  tcase_add_test(tcases_ok, tc_ok_36);

  suite_add_tcase(s, tcases_ok);

  return s;
}