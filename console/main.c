#include "mySimpleComputer.h"
#include "myTerm.h"
#include <stdio.h>
#include <unistd.h>

#define TEST_ACC SC_VAL (0, 0x00, 0x00)
#define TEST_IC SC_IC (0x0E)

#define TEST_FL_OVERFLOW 0
#define TEST_FL_DIVZERO 0
#define TEST_FL_OUTMEM 0
#define TEST_FL_IGNORE 1
#define TEST_FL_INVCMD 1

#define TEST_EDIT_CELL 126

static void
print_labels (void)
{
  mt_setfgcolor (RED);

  mt_gotoXY (1, 15);
  printf ("Оперативная память");
  fflush (stdout);

  mt_gotoXY (ACC_LABEL_ROW, ACC_LABEL_COL);
  printf ("Аккумулятор");
  fflush (stdout);

  mt_gotoXY (FLAGS_LABEL_ROW, FLAGS_LABEL_COL);
  printf ("Регистр флагов");
  fflush (stdout);

  mt_gotoXY (IC_LABEL_ROW, IC_LABEL_COL);
  printf ("Счетчик команд");
  fflush (stdout);

  mt_gotoXY (CMD_LABEL_ROW, CMD_LABEL_COL);
  printf ("Команда");
  fflush (stdout);

  mt_gotoXY (DECODE_LABEL_ROW, DECODE_LABEL_COL);
  printf ("Редактируемая ячейка (формат)");
  fflush (stdout);

  mt_gotoXY (INOUT_ROW - 1, INOUT_COL);
  printf ("IN--OUT");
  fflush (stdout);

  mt_setdefaultcolor ();
}

int
main (void)
{
  int rows, cols;

  if (!isatty (STDOUT_FILENO))
    {
      fprintf (stderr, "Ошибка: вывод не является терминалом.\n");
      return 1;
    }

  if (mt_getscreensize (&rows, &cols) != 0)
    {
      fprintf (stderr, "Ошибка: не удалось определить размер "
                       "терминала.\n");
      return 1;
    }
  if (rows < MIN_ROWS || cols < MIN_COLS)
    {
      fprintf (stderr,
               "Ошибка: размер терминала %dx%d, "
               "требуется минимум %dx%d.\n",
               cols, rows, MIN_COLS, MIN_ROWS);
      return 1;
    }

  sc_memoryInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();
  sc_regInit ();

  sc_memorySet (0, SC_VAL (0, 0x34, 0x34));
  sc_memorySet (1, SC_VAL (0, 0x10, 0x00));
  sc_memorySet (2, SC_VAL (0, 0x11, 0x02));
  sc_memorySet (3, SC_VAL (0, 0x11, 0x03));
  sc_memorySet (4, SC_VAL (0, 0x11, 0x04));
  sc_memorySet (5, SC_VAL (0, 0x11, 0x05));
  sc_memorySet (6, SC_VAL (0, 0x11, 0x06));
  sc_memorySet (7, SC_VAL (0, 0x11, 0x07));
  sc_memorySet (8, SC_VAL (0, 0x11, 0x08));
  sc_memorySet (9, SC_VAL (0, 0x11, 0x09));
  sc_memorySet (10, SC_VAL (0, 0x11, 0x20));
  sc_memorySet (11, SC_VAL (0, 0x11, 0x39));
  sc_memorySet (12, SC_VAL (0, 0x11, 0x40));
  sc_memorySet (13, SC_VAL (0, 0x11, 0x57));
  sc_memorySet (14, SC_VAL (0, 0x00, 0x01));
  sc_memorySet (15, SC_VAL (0, 0x20, 0x7F));
  sc_memorySet (16, SC_VAL (0, 0x30, 0x7E));
  sc_memorySet (50, SC_VAL (0, 0x03, 0x7F));
  sc_memorySet (125, SC_VAL (0, 0x00, 0x01));
  sc_memorySet (127, SC_VAL (0, 0x7F, 0x7F));
  sc_memorySet (126, sc_from_decimal (-2));

  sc_accumulatorSet (sc_from_decimal (-2));
  sc_icounterSet (126);
  sc_regSet (SC_FLAG_OVERFLOW, TEST_FL_OVERFLOW);
  sc_regSet (SC_FLAG_DIVISION_ZERO, TEST_FL_DIVZERO);
  sc_regSet (SC_FLAG_OUT_OF_MEMORY, TEST_FL_OUTMEM);
  sc_regSet (SC_FLAG_IGNORE_PULSE, TEST_FL_IGNORE);
  sc_regSet (SC_FLAG_INVALID_CMD, TEST_FL_INVCMD);

  mt_clrscr ();
  mt_setcursorvisible (0);
  setbuf (stdout, NULL);

  print_labels ();

  for (int i = 0; i < SC_MEMORY_SIZE; i++)
    {
      if (i == TEST_EDIT_CELL)
        printCell (i, BLACK, GREEN);
      else
        printCell (i, GREEN, BLACK);
    }

  printAccumulator ();
  printFlags ();
  printCounters ();
  printCommand ();

  printTerm (0, 0);
  printTerm (1, 0);
  printTerm (2, 0);
  printTerm (124, 0);
  printTerm (125, 0);
  printTerm (126, 0);
  printTerm (127, 0);

  int raw;
  sc_memoryGet (TEST_EDIT_CELL, &raw);
  printDecodedCommand (raw);

  mt_gotoXY (EDITCELL_ROW, EDITCELL_COL);
  mt_setfgcolor (GREEN);
  fflush (stdout);
  mt_setdefaultcolor ();

  mt_gotoXY (MIN_ROWS, 1);
  mt_setcursorvisible (1);
  mt_setdefaultcolor ();

  return 0;
}