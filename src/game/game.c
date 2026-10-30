#include <amurensis.h>


int main(int argc, char *argv[], char *env[])
{
    int i = 0;
    
    IRI_PRINTLN("Amurensis v0.1");
    IriFrontend_Setup();

    for (i = 0; i < 10; i++)
    {
        IRI_PRINTLN("Hello %d!", i);
    }

    IRI_ASSERT_EX(i < 0, "%d", i);
 
    return 0;
}
