#ifdef LOCALE_CPP
#pragma once
#include "DE.h"
#include "EN.h"
#include "EO.h"
const int numLanguages = 3;
const char** languagesTags[] = {DE_tags,EN_tags,EO_tags};
const char** languagesValues[] = {DE_values,EN_values,EO_values};
const int languagesNums[] = {DE_num,EN_num,EO_num};
#endif
