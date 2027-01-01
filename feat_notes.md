# Add commands to exit and pause

1. set terminal to ~(ICANON | ECHO)
2. Enter loop
3. Exit loop on SIGINT
    1. restore terminal
4. Exit loop on 'q'
    1. restore terminal
5. Pause on 'p'
6. Resume on 'r'
