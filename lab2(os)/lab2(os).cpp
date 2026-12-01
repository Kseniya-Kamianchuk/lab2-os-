#include <iostream>
#include <windows.h>
#include <vector>

struct ThreadData {
    int* arr;
    int size;
    int minVal;
    int maxVal;
    double avg;
};

DWORD WINAPI MinMaxThread(LPVOID lpParam)
{
    ThreadData* data = (ThreadData*)lpParam;
    data->minVal = data->arr[0];
    data->maxVal = data->arr[0];
    for (int i = 1; i < data->size; ++i) 
    {
        if (data->arr[i] < data->minVal) data->minVal = data->arr[i];
        Sleep(7);
        if (data->arr[i] > data->maxVal) data->maxVal = data->arr[i];
        Sleep(7);
    }
    std::cout << "Min: " << data->minVal << ", Max: " << data->maxVal << '\n';
    return 0;
}

DWORD WINAPI AverageThread(LPVOID lpParam)
{
    ThreadData* data = (ThreadData*)lpParam;
    long long sum{};
    for (int i = 0; i < data->size; ++i)
    {
        sum += data->arr[i];
        Sleep(12);
    }
    data->avg = sum * 1.0 / data->size;
    std::cout << "Average: " << data->avg << '\n';
    return 0;
}

int main()
{
    int n;
    std::cout << "Enter size: ";
    std::cin >> n;
    int* arr = new int[n];
    for (int i = 0; i < n; ++i)
    {
        std::cin >> arr[i];
    }
    ThreadData data;
    data.arr = arr;
    data.size = n;
    data.minVal = 0;
    data.maxVal = 0;
    data.avg = 0.0;
    HANDLE hMinMax = CreateThread(NULL, 0, MinMaxThread, &data, 0, NULL);
    HANDLE hAverage = CreateThread(NULL, 0, AverageThread, &data, 0, NULL);
    WaitForSingleObject(hMinMax, INFINITE);
    WaitForSingleObject(hAverage, INFINITE);
    CloseHandle(hMinMax);
    CloseHandle(hAverage);
    for (int i = 0; i < n; ++i)
    {
        if (arr[i] == data.minVal || arr[i] == data.maxVal)
        {
            arr[i] = std::round(data.avg);
        }
    }
    std::cout << "Resulting array: ";
    for (int i = 0; i < n; ++i)
    {
        std::cout << arr[i] << " ";
    }
    delete[] arr;
    return 0;
}