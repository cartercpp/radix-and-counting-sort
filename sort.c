#include "sort.h"
#include <stdlib.h>

int CountingSort(int* data, int size)
{
	if ((data == NULL) || (size <= 0))
		return -1;

	int maxValue = 0;
	for (int index = 0; index < size; ++index)
	{
		const int value = data[index];

		if (value > maxValue)
			maxValue = value;
		else if (value < 0)
			return -1;
	}

	int* count = calloc(maxValue + 1, sizeof(int));
	if (count == NULL)
		return -1;

	for (int index = 0; index < size; ++index)
		++count[data[index]];

	int* endpos = malloc(sizeof(int) * (maxValue + 1));
	if (endpos == NULL)
	{
		free(count);
		return -1;
	}

	endpos[0] = count[0];
	for (int value = 1; value <= maxValue; ++value)
		endpos[value] = endpos[value - 1] + count[value];

	int* sortedData = malloc(sizeof(int) * size);
	if (sortedData == NULL)
	{
		free(count);
		free(endpos);
		return -1;
	}

	for (int index = size - 1; index >= 0; --index)
	{
		const int value = data[index];
		--endpos[value];
		sortedData[endpos[value]] = value;
	}

	for (int index = 0; index < size; ++index)
		data[index] = sortedData[index];

	free(count);
	free(endpos);
	free(sortedData);

	return 0;
}

int RadixSort(int* data, int size)
{
	if ((data == NULL) || (size <= 0))
		return -1;

	int maxValue = 0;
	for (int index = 0; index < size; ++index)
	{
		const int value = data[index];

		if (value > maxValue)
			maxValue = value;
		else if (value < 0)
			return -1;
	}

	for (int exp = 1; exp <= maxValue; exp *= 10)
	{
		int* count = calloc(10, sizeof(int));
		if (count == NULL)
			return -1;

		for (int index = 0; index < size; ++index)
			++count[(data[index] / exp) % 10];

		int* endpos = malloc(sizeof(int) * 10);
		if (endpos == NULL)
		{
			free(count);
			return -1;
		}

		endpos[0] = count[0];
		for (int value = 1; value < 10; ++value)
			endpos[value] = endpos[value - 1] + count[value];

		int* sortedData = malloc(sizeof(int) * size);
		if (sortedData == NULL)
		{
			free(count);
			free(endpos);
			return -1;
		}

		for (int index = size - 1; index >= 0; --index)
		{
			const int value = data[index];
			const int digit = (value / exp) % 10;
			--endpos[digit];
			sortedData[endpos[digit]] = value;
		}

		for (int index = 0; index < size; ++index)
			data[index] = sortedData[index];

		free(count);
		free(endpos);
		free(sortedData);
	}

	return 0;
}