#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
  int NbEMax; // nombre d'élément maximum de l'ensemble	最大容量
  int NbE;    // nombre d'élément présents dans l'ensemble 现有容量
  int *tab;   // conteneur des éléments de l'ensemble 数组
} Ensemble;
int *dynamicMemoryAllocationArray(int n) {
  int *array = (int *)calloc(n, sizeof(n));
  return array;
}
Ensemble dynamicMemoryAllocationEnsemble(int n) {
  Ensemble e;
  e.NbEMax = n;
  e.NbE = n;
  e.tab = dynamicMemoryAllocationArray(n);
  return e;
}
void freeEnsemble(Ensemble e) {
  e.NbEMax = 0;
  e.NbE = 0;
  free(e.tab);
}
void printEnsemble(Ensemble e) {
  putchar('[');
  for (int i = 0; i < e.NbEMax - 1; ++i)
    printf("%d, ", e.tab[i]);

  printf("%d ]\n", e.tab[e.NbEMax - 1]);
}
int cmp(const void *a, const void *b) { return *(int *)a - *(int *)b; }
Ensemble arraytoEnsemble(int array[], int n) {
  qsort(array, n, sizeof(int), cmp);
  Ensemble e;
  if (n <= 0) {
    e.NbEMax = 0;
    e.NbE = 0;
    e.tab = NULL;
    return e;
  }

  int arrayTemp[n];
  arrayTemp[0] = array[0];
  int j = 0;
  for (int i = 1; i < n; ++i)
    if (array[i] != array[i - 1])
      arrayTemp[++j] = array[i];
  e = dynamicMemoryAllocationEnsemble(j + 1);
  memcpy(e.tab, arrayTemp, (j + 1) * sizeof(int));
  return e;
}
void insertDisorder(Ensemble *e,
                    int n) { // insert an element at the end of “Ensemble”
  if (e->NbE + 1 > e->NbEMax) {
    e->NbE += 1;
    e->NbEMax += 1;
    e->tab = realloc(e->tab, (e->NbE) * sizeof(int));
  }
  e->tab[e->NbE - 1] = n;
}
void insertOrder(Ensemble *e, int n) {
  if (e->NbE + 1 > e->NbEMax) {
    e->NbE += 1;
    e->NbEMax += 1;
    e->tab = realloc(e->tab, (e->NbE) * sizeof(int));
  }
  int pos;
  for (pos = 0; pos < e->NbE; ++pos)
    if (e->tab[pos] > n)
      break;

  for (int i = e->NbE - 1 - 1; i >= pos; --i)
    e->tab[i + 1] = e->tab[i];

  e->tab[pos] = n;
}
int findDisorder(Ensemble e, int n) {
  for (int i = 0; i < e.NbE; ++i)
    if (e.tab[i] == n)
      return 1;
  return 0;
}
int findOrder(Ensemble e, int n) {
  int left = 0, right = e.NbE - 1;
  if (e.tab[right] == n)
    return 1;
  while (left < right - 1) {
    int mid = (left + right) / 2;
    if (n < e.tab[mid])
      right = mid;
    else if (n == e.tab[mid])
      return 1;
    else
      left = mid;
  }
  return e.tab[left] == n;
}
int max(int a, int b) { return a > b ? a : b; }
Ensemble intersectionDisorder(Ensemble e1, Ensemble e2) {
  int maxsize = max(e1.NbE, e2.NbE);
  int arrayTemp[maxsize];
  int arraySize = -1;
  for (int i = 0; i < e1.NbE; ++i)
    if (findDisorder(e2, e1.tab[i]))
      arrayTemp[++arraySize] = e1.tab[i];

  return arraytoEnsemble(arrayTemp, arraySize + 1);
}
Ensemble intersectionOrder(Ensemble e1, Ensemble e2) {
  int maxsize = max(e1.NbE, e2.NbE);
  int arrayTemp[maxsize];
  int arraySize = -1;
  for (int i = 0; i < e1.NbE; ++i)
    if (findOrder(e2, e1.tab[i]))
      arrayTemp[++arraySize] = e1.tab[i];

  return arraytoEnsemble(arrayTemp, arraySize + 1);
}
Ensemble unionDisorder(Ensemble e1, Ensemble e2) {
  int array1[e1.NbE], array2[e2.NbE];
  memcpy(array1, e1.tab, e1.NbE * sizeof(int));
  memcpy(array2, e2.tab, e2.NbE * sizeof(int));
  Ensemble e3 = arraytoEnsemble(array1, e1.NbE); //排序去重
  Ensemble e4 = arraytoEnsemble(array2, e2.NbE); //排序去重
  int array3[e3.NbE + e4.NbE];
  int array3Size = -1;
  int i = 0, j = 0;
  while (i < e3.NbE && j < e4.NbE) {
    while (e3.tab[i] < e4.tab[j])
      array3[++array3Size] = e3.tab[i++];

    while (e3.tab[i] > e4.tab[j])
      array3[++array3Size] = e4.tab[j++];

    while (e3.tab[i] == e4.tab[j]) {
      array3[++array3Size] = e3.tab[i++];
      j++;
    }
  }
  while (i < e3.NbE)
    array3[++array3Size] = e3.tab[i++];

  while (j < e4.NbE)
    array3[++array3Size] = e4.tab[j++];

  Ensemble e5 = arraytoEnsemble(array3, array3Size + 1);
  return e5;
}
Ensemble unionOrder(Ensemble e1, Ensemble e2) { return unionDisorder(e1, e2); }
int main() {
  printf("generate an \"Ensemble\" of size of 6\n");
  Ensemble ensemble = dynamicMemoryAllocationEnsemble(6);
  printEnsemble(ensemble);
  freeEnsemble(ensemble);
  int arr[5] = {1, 4, 3, 3, 1};
  printf("generate an \"Ensemble\" from an array\n");
  Ensemble ensemble2 = arraytoEnsemble(arr, 5);
  printEnsemble(ensemble2);
  printf("insert a number 7 in the \"Ensemble\"(disordered)\n");
  insertDisorder(&ensemble2, 7);
  printEnsemble(ensemble2);
  printf("insert a number 2 in the \"Ensemble\"(ordered)\n");
  insertOrder(&ensemble2, 2);
  printEnsemble(ensemble2);
  printf("find element in the \"Ensemble\"\n");
  printf("%d %d\n", findDisorder(ensemble2, 6), findDisorder(ensemble2, 7));
  printf("%d %d\n", findOrder(ensemble2, 2), findOrder(ensemble2, 7));
  int arr2[] = {1, 3, 2, 4, 5};
  int arr3[] = {5, 5, 7, 6, 6, 8, 9, 1};
  Ensemble e3 = arraytoEnsemble(arr2, 5);
  Ensemble e4 = arraytoEnsemble(arr3, 8);
  printf("generate the intersection of two \"Ensemble\"\n");
  Ensemble e5 = intersectionDisorder(e3, e4);
  printEnsemble(e5);
  printf("generate the union of two \"Ensemble\"\n");
  Ensemble e6 = unionDisorder(e3, e4);
  printEnsemble(e6);
  Ensemble e7 = unionOrder(e3, e4);
  printEnsemble(e7);
  return 0;
}