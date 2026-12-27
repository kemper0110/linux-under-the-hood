int main(int argc, char **argv, char **envp);
_Noreturn void exit(int code);

__attribute__((naked, noreturn))
void _start(void)
{
    __asm__ volatile (
        "mov %rsp, %rdi\n"
        "call start\n"
        "ud2\n"
    );
}

_Noreturn void start(long *stack)
{
    int argc = (int) stack[0];
    char **argv = (char**)(stack + 1);
    char **envp = argv + argc + 1;

    exit(main(argc, argv, envp));
}
