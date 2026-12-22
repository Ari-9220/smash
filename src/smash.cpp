#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include "Commands.h"
#include "signals.h"

using namespace std;

int main(int argc, char *argv[]) {
    if (signal(SIGINT, ctrlCHandler) == SIG_ERR) {
        perror("smash error: failed to set ctrl-C handler");
    }

    SmallShell &smash = SmallShell::getInstance();
    while (true) {
        cout << smash.getPrompt();
        string cmd_line;
        if (!getline(cin, cmd_line)) { // end of input (Ctrl+D)
            cout << endl;
            break;
        }
        smash.executeCommand(cmd_line.c_str());
    }
    return 0;
}
