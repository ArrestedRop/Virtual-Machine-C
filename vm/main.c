#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#define VM_STACK_CAPACITY 1024

typedef enum {
    TRAP_OK = 0,
    TRAP_STACK_OVERFLOW,
    TRAP_STACK_UNDERFLOW,
    TRAP_ILLEGAL_INST
} Trap;

const char *trap_to_string(Trap trap) {
    switch(trap) {
        case TRAP_OK :
            return "TRAP_OK";
        case TRAP_STACK_OVERFLOW:
            return "TRAP_STACK_OVERFLOW";
        case TRAP_STACK_UNDERFLOW:
            return "TRAP_STACK_UNDERFLOW";
        case TRAP_ILLEGAL_INST:
            return "TRAP_ILLEGAL_INST";
        default: 
            assert(0 && "Unreacheable");
    }
}

typedef int64_t Word;

typedef struct {
    Word stack[VM_STACK_CAPACITY];
    size_t stack_size;
}Vm;

typedef enum {
    INST_PUSH,
    INST_ADD,
}Inst_Type;

typedef struct {
    Inst_Type type;
    Word operand;
}Inst;


// INSTRUCTION MACROS
#define MAKE_INST_PUSH(value) ((Inst) {.type = INST_PUSH, .operand = (value)})
#define MAKE_INST_ADD ((Inst) {.type = INST_ADD})


Inst inst_add(void) {
    return(Inst) {.type = INST_ADD};
}

Trap vm_executable_inst(Vm *vm, Inst inst) {
    switch(inst.type) {
        case INST_PUSH: 
            if(vm->stack_size >= VM_STACK_CAPACITY) {
                return TRAP_STACK_OVERFLOW;
            }
            vm->stack[vm->stack_size++] = inst.operand;
        break;
        case INST_ADD:
        if (vm->stack_size < 2) {
            return TRAP_STACK_UNDERFLOW;
        }
        vm->stack[vm->stack_size - 2] += vm->stack[vm->stack_size - 1];
        vm->stack_size-=1;
        break;
    
        default: 
            return TRAP_ILLEGAL_INST;
    }
    return TRAP_OK;
}

void vm_dump(FILE *stream, const Vm *vm) {
    fprintf(stream, "Stack:\n");
    if(vm->stack_size >0) {
        for(size_t i = 0; i < vm->stack_size; i++) {
            fprintf(stream, " %lld\n", vm->stack[i]);
        }
    }   else {
        fprintf(stream, " <empty>\n");
    }
}

#define ARRAY_LENGHT(arr) (sizeof(arr) / sizeof(arr)[0])

Vm vm = {0};
Inst program[] = {
    MAKE_INST_PUSH(69),
    MAKE_INST_PUSH(420),
    MAKE_INST_ADD,
};

int main()
{
    vm_dump(stdout, &vm);

    for (size_t i = 0; i < ARRAY_LENGHT(program); ++i) {
        Trap trap = vm_executable_inst(&vm, program[i]);
        if(trap != TRAP_OK) {
            fprintf(stderr, "Error detected, Trap activated: %s\n", trap_to_string(trap));
            vm_dump(stderr, &vm);
            exit(1);
        }
    }
    vm_dump(stdout, &vm);
    return 0;
}
