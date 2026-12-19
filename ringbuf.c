
#include <stdio.h>
#include <stdint.h>

#define SIZE 8

uint8_t buffer[SIZE];
uint8_t head = 0, tail = 0, count = 0;

void init(void)
{
    head = 0;
    tail = 0;
    count = 0;
}

int is_full(void)
{
    return count == SIZE;
}

int is_empty(void)
{
    return count == 0;
}

int write_data(uint8_t data)
{
    if (is_full())
        return -1;

    buffer[head] = data;
    head = (head + 1) & (SIZE - 1);
    count++;

    return 0;
}

int read_data(uint8_t *data)
{
    if (is_empty())
        return -1;

    *data = buffer[tail];
    tail = (tail + 1) & (SIZE - 1);
    count--;

    return 0;
}

int main(void)
{
    uint8_t data;
    uint8_t i;

    uint8_t values[] = {
        0x41, 0x42, 0x43, 0x44,
        0x45, 0x46, 0x47, 0x48
    };

    init();

    printf("Ring Buffer Test\n\n");

    /* Write 8 bytes */
    for (i = 0; i < SIZE; i++)
    {
        write_data(values[i]);
        printf("[WRITE] 0x%02X (count=%u)\n",
               (unsigned int)values[i],
               (unsigned int)count);
    }

    /* Write when full */
    if (write_data(0x99) == -1)
        printf("\n[WRITE] FAIL - Buffer Full\n");

    /* Read 3 bytes */
    printf("\nReading 3 bytes:\n");

    for (i = 0; i < 3; i++)
    {
        if (read_data(&data) == 0)
            printf("[READ] 0x%02X (count=%u)\n",
                   (unsigned int)data,
                   (unsigned int)count);
    }

    /* Write 3 new bytes */
    printf("\nWriting 3 new bytes:\n");

    for (i = 0; i < 3; i++)
    {
        write_data(0x49 + i);
        printf("[WRITE] 0x%02X (count=%u)\n",
               (unsigned int)(0x49 + i),
               (unsigned int)count);
    }

    /* Read remaining bytes */
    printf("\nReading remaining bytes:\n");

    while (!is_empty())
    {
        read_data(&data);
        printf("[READ] 0x%02X (count=%u)\n",
               (unsigned int)data,
               (unsigned int)count);
    }

    /* Read when empty */
    if (read_data(&data) == -1)
        printf("\n[READ] FAIL - Buffer Empty\n");

    return 0;
}
