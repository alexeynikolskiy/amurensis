#include <amurensis.h>

int main(int argc, char *argv[], char *env[])
{
    int i = 0;
    
    IRI_PRINTLN("\nAmurensis v0.1\n");
 
    for (i = 0; i < 10; i++)
    {
        IRI_PRINTLN("\nHello %d!", i);
    }

    IRI_ASSERT(i < 0);
 
    return 0;
}