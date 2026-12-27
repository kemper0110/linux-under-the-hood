enum
{
    SYS_write = 1,
    SYS_exit = 60,
    EINTR = 4,
    EIO = 5
};

long syscall(long number, long arg1, long arg2, long arg3,
             long arg4, long arg5, long arg6);

_Noreturn void exit(int code)
{
    syscall(SYS_exit, code, 0, 0, 0, 0, 0);
    __builtin_unreachable();
}

long write(long fd, const void *buf, unsigned long length)
{
    return syscall(SYS_write, fd, (long)buf, length, 0, 0, 0);
}

// Return 0 on success or a negative Linux error code.
long write_all(long fd, const void *buf, unsigned long length)
{
    const char *ptr = buf;
    while (length > 0)
    {
        long written = write(fd, ptr, length);
        if (written == -EINTR)
            continue;
        if (written < 0)
            return written;
        if (written == 0)
            return -EIO;

        ptr += written;
        length -= written;
    }
    return 0;
}

_Noreturn void panic(long error)
{
    char message[] = "write failed: errno=0000\n";
    char *digit = message + sizeof(message) - 2;
    long number = -error;
    do
    {
        *--digit = '0' + number % 10;
        number /= 10;
    } while (number);
    write_all(2, message, sizeof(message) - 1);
    exit(1);
}

void print(const char *text)
{
    unsigned long length = 0;
    while (text[length])
        ++length;

    long error = write_all(1, text, length);
    if (error)
        panic(error);
}

const char *get_env(char **envp, const char *name)
{
    for (; *envp; ++envp)
    {
        const char *entry = *envp;
        unsigned long i = 0;
        while (name[i] && entry[i] == name[i])
            ++i;
        if (!name[i] && entry[i] == '=')
            return entry + i + 1;
    }
    return 0;
}

// The caller provides 12 bytes for a signed 32-bit int including the NUL.
void itoa(long value, char *buffer)
{
    unsigned long magnitude = (unsigned long)value;
    if (value < 0)
    {
        *buffer++ = '-';
        magnitude = 0u - magnitude;
    }

    char digits[10];
    int count = 0;
    do
    {
        digits[count++] = '0' + magnitude % 10;
        magnitude /= 10;
    } while (magnitude);

    while (count)
        *buffer++ = digits[--count];
    *buffer = '\0';
}

int main(int argc, char **argv, char **envp)
{
    print("program start\n");

    char argc_s[12];
    itoa(argc, argc_s);
    print("argc=");
    print(argc_s);
    print("\n");

    for (char** arg = argv; *arg != 0; arg++) {
        print(*arg);
        print(" ||| ");
    }
    print("\n");

    for (char** env = envp; *env != 0; env++) {
        print(*env);
        print("\n");
    }
    print("\n");

    return 0;
}
