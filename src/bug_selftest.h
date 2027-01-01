#ifndef BBB_BUG_SELFTEST_H
#define BBB_BUG_SELFTEST_H
/* Regression checks use real local DAT artwork and MAPS, without audio. */
void bug_selftest_run(void (*check)(int, const char *));
#endif
