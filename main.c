#include <stdio.h>
#include "sort.h"

int main()
{
	int data1[] = { 5, 4, 3, 2, 1 };
	CountingSort(data1, 5);
	for (int i = 0; i < 5; ++i)
		printf("%d ", data1[i]);
	printf("\n");

	int data2[] = { 67, 42, 41, 100, 32 };
	RadixSort(data2, 5);
	for (int i = 0; i < 5; ++i)
		printf("%d ", data2[i]);
	printf("\n");
}