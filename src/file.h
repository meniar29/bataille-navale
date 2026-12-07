#ifndef FILE_H
#define FILE_H

#include "structures.h"

void file_init(File *f);
int  file_vide(const File *f);
int  enfiler(File *f, int l, int c);       
int  defiler(File *f, int *l, int *c);     
void vider_file(File *f);
int  file_contient(const File *f, int l, int c);

#endif
