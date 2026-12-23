#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#include<stdbool.h>
#include<errno.h>
#include<string.h>
#include<limits.h>


#define BIT_WIDTH 32

void clear_input_buffer(void){

    int c;
    while((c = getchar()) != '\n' && c != EOF );

}

uint32_t read_uint(void){
    char buf[64];
    while(1){
        printf("Enter an unsigned 32-bit integer (0..4294967295): ");
        if(fgets(buf, sizeof(buf), stdin) == NULL){
            printf("\nEOF reached. Defaulting to 0.\n");
            return 0;
        }

        if (strchr(buf, '\n') == NULL)
        {
            clear_input_buffer();
            printf("Input too long. Please try again.\n");
            continue;
        }

        const char *p = buf;
        
        while(*p == ' '|| *p == '\t'){
            p++;
        }

        if(*p == '\n' || *p == '\0'){
            printf("Empty input. Please enter a number.\n");
            continue;
        }
        if (*p == '-') {
            printf("Negative numbers are not allowed.\n");
            continue;
        }

        errno = 0;
        char *endptr = NULL;
        unsigned long val = strtoul(p, &endptr, 10);

        while(*endptr == ' ' || *endptr == '\t'){
            endptr++;
        }
            if (endptr == p || (*endptr != '\n' && *endptr != '\0')) {
            printf("Invalid number. Please enter digits only.\n");
            continue;
        }

        if (errno == ERANGE || val > UINT32_MAX) {
            printf("Out of range. Enter a value between 0 and 4294967295.\n");
            continue;
        }

        return (uint32_t)val;
    }  

}

bool is_valid_bit_index(int pos){
    if(pos>=0 && pos< BIT_WIDTH){
        return true;
    }
    else{
        return false;
    }

}

int read_bit_index(void){
    
    char buf[64];

    while(1){
        printf("Enter bit index (0..31) : ");

        if (fgets(buf, sizeof(buf), stdin) == NULL){
            printf("\nEOF reached. \n");
            return -1;
        }

        if(strchr(buf, '\n') == NULL){
            clear_input_buffer();
            printf("Input too long. PLease try again.\n");
            continue;
        }

        const char *p = buf;

        while(*p == ' ' || *p == '\t'){
            p++;
        }

        if(*p == '\n' || *p == '\0'){
            printf("Empty input. Please enter a bit index.\n");
            continue;
        }

        errno = 0;
        char *endptr = NULL;
        long val = strtol(p, &endptr, 10);
        
        while(*endptr == ' ' || *endptr == '\t'){
            endptr++;
        }

        if (endptr == p || (*endptr != '\n' && *endptr != '\0')) {
            printf("Invalid input. Please enter an integer.\n");
            continue;
        }
        if (errno == ERANGE || val < INT_MIN || val > INT_MAX) {
            printf("Number out of range.\n");
            continue;
        }

        if (!is_valid_bit_index((int)val)) {
            printf("Bit index must be between 0 and %d.\n", BIT_WIDTH - 1);
            continue;
        }

        return (int)val;

    }

}

int get_bit(uint32_t value, int pos){

    if(!is_valid_bit_index(pos)){
        return -1;
    }

    uint32_t bit = (value >> pos) & 1U;
    return (int)bit;   

}

void print_unsigned_decimal(uint32_t value){

    printf("Unsigned decimal : %u\n", value);

}

void print_signed_decimal(uint32_t value){

    int32_t signed_val = (int32_t)value;
    printf("Signed decimal   : %d\n", signed_val);

}

void print_hexadecimal(uint32_t value){

    printf("Hexadecimal      : 0x%08X\n", value);
    
}

void print_binary(uint32_t value){

    printf("Binary           : ");
    for (int i = BIT_WIDTH - 1; i >= 0; i--) {
        printf("%d", get_bit(value, i));

        if(i>0 && i%4 == 0){
            putchar(' ');
        }

    }

    putchar('\n');
}

void print_bit_indices(int high, int low){

    printf("Bit: ");
    for(int i = high; i>= low; i--){
        printf("%2d ", i);

        if(i>low && i%4==0){
            putchar(' ');
        }

    }

    putchar('\n');
}

void print_bit_values(uint32_t value, int high, int low){

    printf("Val :");

    for(int i = high; i>=low; i--){
        printf("%2d ", get_bit(value, i));
        if(i>low && i%4==0){
            putchar(' ');
        }
    }
    putchar('\n');
}

void print_bit_table(uint32_t value){

    printf("\nBit Table:\n");
    print_bit_indices(31,16);
    print_bit_values(value, 31, 16);
    putchar('\n');
    print_bit_indices(15,0);
    print_bit_values(value, 15, 0);

}

void print_value_summary(uint32_t value){

    printf("\n=== Value Summary ===\n");
    print_unsigned_decimal(value);
    print_signed_decimal(value);
    print_hexadecimal(value);
    print_binary(value);
    print_bit_table(value);
    printf("=====================\n");

}

uint32_t set_bit(uint32_t value, int pos){
    if (!is_valid_bit_index(pos)) {
        return value;
    }

    uint32_t mask = 1U << pos;
    return value | mask;

}

uint32_t clear_bit(uint32_t value, int pos){
    if (!is_valid_bit_index(pos)){
        return value;
    }

    uint32_t mask = ~(1U << pos);
    return value&mask;

}

uint32_t toggle_bit(uint32_t value, int pos){
    if (!is_valid_bit_index(pos)){
        return value;
    }

    uint32_t mask = 1U << pos;
    return value^mask;

}

void print_mask_preview(const char *op_name, uint32_t mask){
    printf("\nOperation        : %s\n", op_name);
    printf("Mask (hex)       : 0x%08X\n", mask);
    print_binary(mask);

}

void print_menu(void) {
    printf("\nChoose an action:\n");
    printf("  1. Set a bit (OR)\n");
    printf("  2. Clear a bit (AND NOT)\n");
    printf("  3. Toggle a bit (XOR)\n");
    printf("  4. Enter a new value\n");
    printf("  5. Inspect memory bytes\n");
    printf("  6. Endianness explanation\n");
    printf("  0. Quit\n");
}

int read_menu_choice(void){
    char buf[64];

    while(1){
        printf("Choice (0..6): ");
        if(fgets(buf, sizeof(buf), stdin) == NULL){
            printf("\nEOF reached. Exiting.\n");
            return 0;
        }
        if (strchr(buf, '\n') == NULL) {
            clear_input_buffer();
            printf("Input too long. Please try again.\n");
            continue;
        }
         const char *p = buf;
        while (*p == ' ' || *p == '\t') {
            p++;
        }

        if (*p == '\n' || *p == '\0') {
            printf("Empty input. Please enter a choice.\n");
            continue;
        }

        errno = 0;
        char *endptr = NULL;
        long val = strtol(p, &endptr, 10);

        while (*endptr == ' ' || *endptr == '\t') {
            endptr++;
        }

        if (endptr == p || (*endptr != '\n' && *endptr != '\0')) {
            printf("Invalid input. Please enter a number from 0 to 6.\n");
            continue;
        }

        if (errno == ERANGE || val < 0 || val > 6) {
            printf("Please choose a number between 0 and 6.\n");
            continue;
        }

        return (int)val;    
    }
}

uint32_t handle_bit_operation(uint32_t value, int choice) {
    int pos = read_bit_index();
    if (pos < 0) {
        return value;
    }

    switch (choice) {
        case 1:
            print_mask_preview("SET (OR)", 1U << pos);
            return set_bit(value, pos);
        case 2:
            print_mask_preview("CLEAR (AND NOT)", ~(1U << pos));
            return clear_bit(value, pos);
        case 3:
            print_mask_preview("TOGGLE (XOR)", 1U << pos);
            return toggle_bit(value, pos);
        default:
            return value;
    }
}

void print_memory_bytes(uint32_t value) {
    const unsigned char *bytes = (const unsigned char *)&value;

    printf("\nMemory Bytes (in address order):\n");
    for (size_t i = 0; i < sizeof(value); i++) {
        printf("  Offset +%zu : 0x%02X\n", i, bytes[i]);
    }
}

void print_byte_addresses(uint32_t value) {
    const unsigned char *bytes = (const unsigned char *)&value;

    printf("\nMemory Byte Addresses:\n");
    for (size_t i = 0; i < sizeof(value); i++) {
        printf("  Addr %p (offset +%zu) : 0x%02X\n",
               (const void *)(bytes + i), i, bytes[i]);
    }
}

bool is_little_endian(void) {
    uint32_t sample = 0x01020304U;
    const unsigned char *bytes = (const unsigned char *)&sample;
    return bytes[0] == 0x04U;
}

void print_endianness_explanation(void) {
    printf("\n=== Endianness ===\n");
    if (is_little_endian()) {
        printf("Detected byte order: Little-Endian\n");
    } else {
        printf("Detected byte order: Big-Endian\n");
    }

    printf("\nHow 0x01020304 is stored across 4 consecutive bytes:\n");
    printf("  Little-Endian : 04 03 02 01 (least-significant byte first)\n");
    printf("  Big-Endian    : 01 02 03 04 (most-significant byte first)\n");

    printf("\nWhy byte order differs between systems:\n");
    printf("  - Little-Endian (x86/x64, most ARM) places the LSB at the lowest\n");
    printf("    address, simplifying arithmetic carry logic and casting to\n");
    printf("    smaller integer types at the same address.\n");
    printf("  - Big-Endian (network protocols, legacy mainframes) stores the\n");
    printf("    MSB first, matching human reading order and making byte-by-byte\n");
    printf("    comparisons natural from the first byte.\n");
    printf("==================\n");
}

int main(void) {
    printf("=== Binary and Hex Explorer ===\n");
    uint32_t value = read_uint();

    while (1) {
        print_value_summary(value);
        print_menu();
        int choice = read_menu_choice();

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        } else if (choice >= 1 && choice <= 3) {
            value = handle_bit_operation(value, choice);
        } else if (choice == 4) {
            value = read_uint();
                } else if (choice == 5) {
            print_memory_bytes(value);
            print_byte_addresses(value);
        } else if (choice == 6) {
            print_endianness_explanation();
        }
    }

    return 0;
}

