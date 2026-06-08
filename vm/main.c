#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include <errno.h>

// MACROS
#define ARRAY_LENGHT(arr) (sizeof(arr) / sizeof(arr)[0])
#define VM_STACK_CAPACITY 1024
#define VM_PROGRAM_CAPACITY 1024
#define VM_EXECUTION_LIMIT 64

/// TRAP TYPES DEFINITION
typedef enum {
    TRAP_OK = 0,
    TRAP_STACK_OVERFLOW,
    TRAP_STACK_UNDERFLOW,
    TRAP_ILLEGAL_INST,
    TRAP_ILLEGAL_INST_ACCESS,
    TRAP_ILLEGAL_OPERAND,
    TRAP_DIVISION_BY_ZERO,
} Trap;

// DEBUG FUNCTION TO PRINT THE DETECTED TRAP AS A STRING
const char *trap_to_string(Trap trap) 
{
    switch(trap) {
        case TRAP_OK :
            return "TRAP_OK";
        case TRAP_STACK_OVERFLOW:
            return "TRAP_STACK_OVERFLOW";
        case TRAP_STACK_UNDERFLOW:
            return "TRAP_STACK_UNDERFLOW";
        case TRAP_ILLEGAL_INST:
            return "TRAP_ILLEGAL_INST";
        case TRAP_ILLEGAL_INST_ACCESS:
            return "TRAP_ILLEGAL_INST_ACCESS";
        case TRAP_ILLEGAL_OPERAND:
            return "TRAP_ILLEGAL_OPERAND";
        case TRAP_DIVISION_BY_ZERO:
            return "TRAP_DIVISION_BY_ZERO"; 
        default: 
            assert(0 && "trap_to_string: Unreacheable");
    }
}

// WORD TYPE
typedef int64_t Word;

// INSTRUCTION TYPES
typedef enum {
    INST_PUSH,
    INST_DUP,
    INST_PLUS,
    INST_MINUS,
    INST_MULTIPLY,
    INST_DIVIDE,
    INST_JMP,
    INST_JMP_IF,
    INST_EQ,
    INST_HALT,
    INST_PRINT_DEBUG,
}Inst_Type;

// DEBUG FUNCTION, PERMITS TO PRINT THE INSTRUCTION TYPE AS A STRING
const char *inst_type_to_cstrg(Inst_Type type) 
{
    switch(type) {
            case INST_PUSH:        return "INST_PUSH";
            case INST_DUP:         return "INST_DUP";
            case INST_PLUS:        return "INST_PLUS";
            case INST_MINUS:       return "INST_MINUS";
            case INST_MULTIPLY:    return "INST_MULTIPLY";
            case INST_DIVIDE:      return "INST_DIVIDE";
            case INST_JMP:         return "INST_JMP";
            case INST_JMP_IF:      return "INST_JMP_IF";
            case INST_EQ:          return "INST_EQ";    
            case INST_HALT:        return "INST_HALT";
            case INST_PRINT_DEBUG: return "INST_PRINT_DEBUG";
            default: assert(0 && "inst_type_to_crtrg: Unreachable");
    }
}

// INSTRUCTION STRUCTURE
typedef struct {
    Inst_Type type;
    Word operand;
}Inst;

// VIRTUAL MACHINE STRUCTURE
typedef struct {
    Word stack[VM_STACK_CAPACITY];
    Word stack_size;
    
    Inst program[VM_PROGRAM_CAPACITY];
    Word program_size;

    Word ip;
    int halt;
}Vm;

// INSTRUCTION MACROS
#define MAKE_INST_PUSH(value) {.type = INST_PUSH, .operand = (value)}
#define MAKE_INST_PLUS        {.type = INST_PLUS}
#define MAKE_INST_MINUS       {.type = INST_MINUS}
#define MAKE_INST_MULTIPLY    {.type = INST_MULTIPLY}
#define MAKE_INST_DIVIDE      {.type = INST_DIVIDE}
#define MAKE_INST_JMP(addr)   {.type = INST_JMP, .operand = (addr)}
#define MAKE_INST_DUP(addr)   {.type = INST_DUP, .operand = (addr)}
#define MAKE_INST_HALT        {.type = INST_HALT, .operand = (address)}

// INSTRUCTION EXECUTOR
Trap vm_executable_inst(Vm *vm) 
{
    // CHECKS IF THE INSTRUCTION POINTER IS WITHIN THE PROGRAM BOUNDARIESD
    if (vm->ip < 0 || vm->ip >= vm->program_size) 
        return TRAP_ILLEGAL_INST_ACCESS;

    Inst inst = vm->program[vm->ip];

    switch(inst.type) {
        // PUSHES A NUMBER INTO THE STACK
        case INST_PUSH: 
            if(vm->stack_size >= VM_STACK_CAPACITY) return TRAP_STACK_OVERFLOW;
            vm->stack[vm->stack_size++] = inst.operand;
            vm->ip += 1;
        break;

        //SUMS THE TWO PREVIOUS NUMBERS INSIDE THE STACK
        case INST_PLUS:
            if (vm->stack_size < 2) return TRAP_STACK_UNDERFLOW;
            vm->stack[vm->stack_size - 2] += vm->stack[vm->stack_size - 1];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;

        //SUBSTRACTS THE TWO PREVIOUS NUMBERS INSIDE THE STACK
        case INST_MINUS:
            if(vm->stack_size < 2) return TRAP_STACK_OVERFLOW;
            vm->stack[vm->stack_size - 2] -= vm->stack[vm->stack_size - 1];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;

        // MULTIPLYS THE TWO PREVIOUS NUMBERS INSIDE THE STACK
        case INST_MULTIPLY:
            if(vm->stack_size < 2) return TRAP_STACK_OVERFLOW;
            vm->stack[vm->stack_size - 2] *= vm->stack[vm->stack_size - 1];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;

        // DIVIDES THE TWO PREVIOUS NUMBERS INSIDE THE STACK
        case INST_DIVIDE:
            if(vm->stack[vm->stack_size - 1] == 0) return TRAP_DIVISION_BY_ZERO;
            if(vm->stack_size < 2) return TRAP_STACK_OVERFLOW;
            vm->stack[vm->stack_size - 2] /= vm->stack[vm->stack_size - 1];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;

        // JUMPS TO THE INSTRUCTION ADDRESS SPECIFIED IN THE OPERAND
        case INST_JMP:  vm->ip = inst.operand; break;

        // JUMPS TO THE INSTRUCTION ADDRESS SPECIFIED IN THE OPERAND IF THE LAST NUMBER INSIDE THE STACK IS NOT ZERO
        case INST_JMP_IF:
            if (vm->stack_size < 2) return TRAP_STACK_UNDERFLOW;
            if (vm->stack[vm->stack_size - 1]) {
                vm->stack_size -= 1;
                vm->ip = inst.operand;
            } else {
             vm->ip += 1;
            }
        break;

        // HALTS THE EXECUTION OF THE PROGRAM
        case INST_HALT: vm->halt = 1; break;

        case INST_EQ:
            if (vm->stack_size < 2) return TRAP_STACK_UNDERFLOW;
            vm->stack[vm->stack_size - 2] = vm->stack[vm->stack_size - 1] == vm->stack[vm->stack_size-2];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;
        
        // PRINTS THE LAST NUMBER INSIDE THE STACK
        case INST_PRINT_DEBUG:
            if (vm->stack_size < 1) return TRAP_STACK_UNDERFLOW;
            printf("%lld", vm->stack[vm->stack_size - 1]);
            vm->stack_size -= 1;
            vm->ip += 1;
            break;
        
        // DUPLICATES THE NUMBER INSIDE THE STACK SPECIFIED IN THE OPERAND
        case INST_DUP:
            if (vm->stack_size >= VM_STACK_CAPACITY) return TRAP_STACK_OVERFLOW;
            if (vm->stack_size - inst.operand <= 0) return TRAP_STACK_UNDERFLOW;
            if (inst.operand < 0) return TRAP_ILLEGAL_OPERAND;

            vm->stack[vm->stack_size] = vm->stack[vm->stack_size - 1 - inst.operand];
            vm->stack_size += 1;
            vm->ip += 1;
            break;
        // IF THE INSTRUCTION IS NOT RECOGNIZED, DETECTS AN ILLEGAL INTRUCTION TYPE
        default: 
            return TRAP_ILLEGAL_INST;
    }
    return TRAP_OK;
}


// PROGRAM LOADER (FROM MEMORY)
void vm_load_program_from_memory(Vm *vm, Inst *program, size_t program_size)
{
    assert(program_size < VM_PROGRAM_CAPACITY);
    memcpy(vm->program, program, sizeof(program[0]) * program_size);
    vm->program_size = program_size;
}

// PROGRAM LOADER (FROM FILE)
void vm_load_program_from_file(Vm *vm, const char *file_path) 
{
    // OPENS THE FILE USING BINARIES
    FILE *f = fopen(file_path, "rb");
    if(!f) {
        fprintf(stderr, "ERROR: Could not open file '%s': %s\n",
            file_path, strerror(errno));
            exit(1);
    }

    //CHECKS THE END OF THE FILE TO GET ITS SIZE, THEN CHECKS IF THE SIZE IS VALID
    if (fseek(f, 0, SEEK_END) < 0) {
        fprintf(stderr, "ERROR:Could not read file '%s: %s\n'",
             file_path, strerror(errno));
        exit(1);
    }

    // GETS THE SIZE OF THE FILE
    long m = ftell(f);

    // CHECKS IF THE SIZE OF THE FILE IS VALID
    if(m < 0) {
       fprintf(stderr, "ERROR:Could not read file '%s: %s\n'",
             file_path, strerror(errno));
        exit(1); 
    }

    // CHECKS IF THE FILE SIZE IS WITHIN THE PROGRAM CAPACITY
    if(fseek(f, 0, SEEK_SET) < 0) {
       fprintf(stderr, "ERROR:Could not read file '%s: %s\n'",
             file_path, strerror(errno));
        exit(1);  
    }

    // CHECKS IF THE FILE SIZE IS A MULTIPLE OF THE INSTRUCTION SIZE
    assert(m % sizeof(vm->program[0]) == 0);
    // CHECKS IF THE SIZE OF THE FILE IS WITHIN THE PROGRAM CAPACITY
    assert((size_t)m <= VM_PROGRAM_CAPACITY * sizeof(vm->program[0]));

    // READS THE CONTENT OF THE FILE INTO THE PROGRAM CAPACITY
    vm->program_size = fread(vm->program, sizeof(vm->program[0]),
                            m/sizeof(vm->program[0]), f);

    // CHECKS IF THERE WAS AN ERROR WHILE READING THE FILE
    if (ferror(f)) 
    {
        fprintf(stderr, "ERROR: Could not read file '%s: %s\n'",
             file_path, strerror(errno));
        exit(1);
    }
    //CLOSES THE FILE
    fclose(f);
}

// PROGRAM SAVER (TO FILE)
void vm_save_program_to_file(Inst *program, size_t program_size,
                            const char *file_path)
{
    // OPENS THE FILE USING BINARIES
    FILE *f = fopen(file_path, "wb");

    // CHECKS IF THE FILE WAS OPENED SUCCESSFULLY
    if (!f) {
        fprintf(stderr, "ERROR: COULD NOT OPEN FILE '%s': %s\n", 
                file_path, strerror(errno));
        exit(1);
    }
    
    //WRITES THE CONTENT OF THE PROGRAM INTO THE FILE
    fwrite(program, sizeof(program[0]), program_size, f);
    //
    if (ferror(f)) {
        fprintf(stderr,"ERROR: Could not write to file '%s' %s\n", 
            file_path, strerror(errno));
        exit(1);
    }
    fclose(f);
}

// DEBUG FUNCTION (PRINTS THE CONTENT OF THE STACK)
void vm_dump_stack(FILE *stream, const Vm *vm) 
{
    fprintf(stream, "Stack:\n");
    if(vm->stack_size >0) {
        for(size_t i = 0; i < vm->stack_size; i++) {
            fprintf(stream, " %lld\n", vm->stack[i]);
        }
    }   else {
        fprintf(stream, " <empty>\n");
    }
}

const char *source_code =
    "push 0\n"
    "push 1\n"
    "dup 1\n"
    "dup 1\n"
    "plus\n"
    "jmp 2\n";

size_t translate_asm(const char *source_code, 
                    Inst *program, size_t program_capacity )
{
    while(source_code != NULL) {
        char *end = strchr(source_code, '\n');
        size_t n = source_code - end;
        printf("#%s#\n", source_code);
        printf("#%s#\n", source_code);
    }
    return 0;
}

// PROGRAM TESTER
Vm vm = {0};

// MAIN
int main()
{   
    // vm_load_program_from_memory(&vm, program, ARRAY_LENGHT(program));
    vm_load_program_from_file(&vm,"./fib.vm");
    for (int i = 0;  i < 69 && !vm.halt; i++) {
        Trap trap = vm_executable_inst(&vm);
        vm_dump_stack(stdout, &vm);
        if(trap != TRAP_OK) {
            fprintf(stderr, "Error detected, Trap activated: %s\n", trap_to_string(trap));
            exit(1);
        }
    }
    vm_dump_stack(stdout, &vm);

    return 0;
}