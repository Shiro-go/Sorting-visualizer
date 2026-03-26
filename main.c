#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_SIZE 60
#define MIN_VALUE 1
#define MAX_VALUE 30

#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_WHITE   "\033[37m"

typedef struct s_visual
{
    int delay_us;
    int highlight_a;
    int highlight_b;
    int pivot;
    int sorted_from;
    int sorted_to;
}   t_visual;

static void clear_screen(void)
{
    printf("\033[2J\033[H");
}

static void sleep_visual(int delay_us)
{
    usleep(delay_us);
}

static void print_title(const char *title)
{
    printf(COLOR_CYAN "========================================\n" COLOR_RESET);
    printf(COLOR_CYAN "      TERMINAL SORTING VISUALIZER       \n" COLOR_RESET);
    printf(COLOR_CYAN "========================================\n\n" COLOR_RESET);
    printf(COLOR_YELLOW "%s\n\n" COLOR_RESET, title);
}

static void print_array(int *arr, int size, t_visual *v)
{
    int i, j;

    clear_screen();
    print_title("Watching the algorithm work...");

    for (i = MAX_VALUE; i >= 1; i--)
    {
        for (j = 0; j < size; j++)
        {
            if (arr[j] >= i)
            {
                if (j == v->pivot)
                    printf(COLOR_MAGENTA "██ " COLOR_RESET);
                else if (j == v->highlight_a || j == v->highlight_b)
                    printf(COLOR_RED "██ " COLOR_RESET);
                else if (j >= v->sorted_from && j <= v->sorted_to)
                    printf(COLOR_GREEN "██ " COLOR_RESET);
                else
                    printf(COLOR_BLUE "██ " COLOR_RESET);
            }
            else
                printf("   ");
        }
        printf("\n");
    }

    for (i = 0; i < size; i++)
        printf("-- ");
    printf("\n");

    for (i = 0; i < size; i++)
        printf("%2d ", arr[i]);
    printf("\n");
}

static void render(int *arr, int size, t_visual *v)
{
    print_array(arr, size, v);
    sleep_visual(v->delay_us);
}

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void init_visual(t_visual *v, int delay_us)
{
    v->delay_us = delay_us;
    v->highlight_a = -1;
    v->highlight_b = -1;
    v->pivot = -1;
    v->sorted_from = -1;
    v->sorted_to = -1;
}

static void mark_all_sorted(int *arr, int size, t_visual *v)
{
    v->highlight_a = -1;
    v->highlight_b = -1;
    v->pivot = -1;
    v->sorted_from = 0;
    v->sorted_to = size - 1;
    render(arr, size, v);
}

static void bubble_sort_visual(int *arr, int size, t_visual *v)
{
    int i, j;

    for (i = 0; i < size - 1; i++)
    {
        for (j = 0; j < size - i - 1; j++)
        {
            v->highlight_a = j;
            v->highlight_b = j + 1;
            v->sorted_from = size - i;
            v->sorted_to = size - 1;
            render(arr, size, v);

            if (arr[j] > arr[j + 1])
            {
                swap(&arr[j], &arr[j + 1]);
                render(arr, size, v);
            }
        }
    }
    mark_all_sorted(arr, size, v);
}

static void selection_sort_visual(int *arr, int size, t_visual *v)
{
    int i, j, min_idx;

    for (i = 0; i < size - 1; i++)
    {
        min_idx = i;
        for (j = i + 1; j < size; j++)
        {
            v->highlight_a = min_idx;
            v->highlight_b = j;
            v->sorted_from = 0;
            v->sorted_to = i - 1;
            render(arr, size, v);

            if (arr[j] < arr[min_idx])
            {
                min_idx = j;
                v->highlight_a = min_idx;
                v->highlight_b = j;
                render(arr, size, v);
            }
        }
        if (min_idx != i)
        {
            v->highlight_a = i;
            v->highlight_b = min_idx;
            swap(&arr[i], &arr[min_idx]);
            render(arr, size, v);
        }
    }
    mark_all_sorted(arr, size, v);
}

static void insertion_sort_visual(int *arr, int size, t_visual *v)
{
    int i, j, key;

    for (i = 1; i < size; i++)
    {
        key = arr[i];
        j = i - 1;

        v->highlight_a = i;
        v->highlight_b = j;
        v->sorted_from = 0;
        v->sorted_to = i - 1;
        render(arr, size, v);

        while (j >= 0 && arr[j] > key)
        {
            v->highlight_a = j;
            v->highlight_b = j + 1;
            arr[j + 1] = arr[j];
            render(arr, size, v);
            j--;
        }
        arr[j + 1] = key;
        v->highlight_a = j + 1;
        v->highlight_b = i;
        render(arr, size, v);
    }
    mark_all_sorted(arr, size, v);
}

static int partition_visual(int *arr, int low, int high, int size, t_visual *v)
{
    int pivot = arr[high];
    int i = low - 1;
    int j;

    v->pivot = high;
    for (j = low; j < high; j++)
    {
        v->highlight_a = j;
        v->highlight_b = i + 1;
        render(arr, size, v);

        if (arr[j] < pivot)
        {
            i++;
            v->highlight_a = i;
            v->highlight_b = j;
            swap(&arr[i], &arr[j]);
            render(arr, size, v);
        }
    }
    v->highlight_a = i + 1;
    v->highlight_b = high;
    swap(&arr[i + 1], &arr[high]);
    render(arr, size, v);

    v->pivot = -1;
    return (i + 1);
}

static void quick_sort_recursive(int *arr, int low, int high, int size, t_visual *v)
{
    int pi;

    if (low < high)
    {
        pi = partition_visual(arr, low, high, size, v);
        quick_sort_recursive(arr, low, pi - 1, size, v);
        quick_sort_recursive(arr, pi + 1, high, size, v);
    }
}

static void quick_sort_visual(int *arr, int size, t_visual *v)
{
    quick_sort_recursive(arr, 0, size - 1, size, v);
    mark_all_sorted(arr, size, v);
}

static void merge(int *arr, int left, int mid, int right, int size, t_visual *v)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = malloc(sizeof(int) * n1);
    int *R = malloc(sizeof(int) * n2);
    int i, j, k;

    if (!L || !R)
    {
        free(L);
        free(R);
        return;
    }

    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;
    while (i < n1 && j < n2)
    {
        v->highlight_a = left + i;
        v->highlight_b = mid + 1 + j;
        render(arr, size, v);

        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
        render(arr, size, v);
    }

    while (i < n1)
    {
        v->highlight_a = left + i;
        v->highlight_b = k;
        arr[k++] = L[i++];
        render(arr, size, v);
    }

    while (j < n2)
    {
        v->highlight_a = mid + 1 + j;
        v->highlight_b = k;
        arr[k++] = R[j++];
        render(arr, size, v);
    }

    free(L);
    free(R);
}

static void merge_sort_recursive(int *arr, int left, int right, int size, t_visual *v)
{
    int mid;

    if (left < right)
    {
        mid = left + (right - left) / 2;
        merge_sort_recursive(arr, left, mid, size, v);
        merge_sort_recursive(arr, mid + 1, right, size, v);
        merge(arr, left, mid, right, size, v);
    }
}

static void merge_sort_visual(int *arr, int size, t_visual *v)
{
    merge_sort_recursive(arr, 0, size - 1, size, v);
    mark_all_sorted(arr, size, v);
}

static void fill_random_array(int *arr, int size)
{
    int i;

    for (i = 0; i < size; i++)
        arr[i] = (rand() % MAX_VALUE) + MIN_VALUE;
}

static int ask_sort_choice(void)
{
    int choice;

    printf(COLOR_CYAN "Choose a sorting algorithm:\n" COLOR_RESET);
    printf("1. Bubble Sort\n");
    printf("2. Selection Sort\n");
    printf("3. Insertion Sort\n");
    printf("4. Quick Sort\n");
    printf("5. Merge Sort\n");
    printf("Choice: ");
    if (scanf("%d", &choice) != 1)
        return (-1);
    return (choice);
}

static int ask_array_size(void)
{
    int size;

    printf("Array size (5-%d): ", MAX_SIZE);
    if (scanf("%d", &size) != 1)
        return (-1);
    if (size < 5 || size > MAX_SIZE)
        return (-1);
    return (size);
}

static int ask_speed_us(void)
{
    int ms;

    printf("Delay between steps in milliseconds (10-1000): ");
    if (scanf("%d", &ms) != 1)
        return (-1);
    if (ms < 10 || ms > 1000)
        return (-1);
    return (ms * 1000);
}

static const char *sort_name(int choice)
{
    if (choice == 1) return "Bubble Sort";
    if (choice == 2) return "Selection Sort";
    if (choice == 3) return "Insertion Sort";
    if (choice == 4) return "Quick Sort";
    if (choice == 5) return "Merge Sort";
    return "Unknown";
}

int main(void)
{
    int arr[MAX_SIZE];
    int size;
    int choice;
    int delay_us;
    t_visual v;

    srand((unsigned int)time(NULL));

    clear_screen();
    print_title("Set up your visualization");

    choice = ask_sort_choice();
    if (choice < 1 || choice > 5)
    {
        printf(COLOR_RED "Invalid sort choice.\n" COLOR_RESET);
        return (1);
    }

    size = ask_array_size();
    if (size == -1)
    {
        printf(COLOR_RED "Invalid array size.\n" COLOR_RESET);
        return (1);
    }

    delay_us = ask_speed_us();
    if (delay_us == -1)
    {
        printf(COLOR_RED "Invalid speed.\n" COLOR_RESET);
        return (1);
    }

    fill_random_array(arr, size);
    init_visual(&v, delay_us);

    clear_screen();
    print_title(sort_name(choice));
    printf("Press ENTER to start...");
    getchar();
    getchar();

    render(arr, size, &v);

    if (choice == 1)
        bubble_sort_visual(arr, size, &v);
    else if (choice == 2)
        selection_sort_visual(arr, size, &v);
    else if (choice == 3)
        insertion_sort_visual(arr, size, &v);
    else if (choice == 4)
        quick_sort_visual(arr, size, &v);
    else if (choice == 5)
        merge_sort_visual(arr, size, &v);

    printf("\n" COLOR_GREEN "Sorting complete.\n" COLOR_RESET);
    return (0);
}
