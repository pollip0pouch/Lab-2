#include <iostream>
#include <cstdlib>
#include <time.h>
#include <math.h>
#include <errno.h>   
#include <string>
#include <sstream>
#include <fstream>
#include <windows.h>

using namespace std;

//will be changed when not using sim
const string exec_name = "ousbMotorSim";

string ousb_cmd(string cmd, bool &ok){
    ok = true;
    FILE *fpipe = _popen(cmd.c_str(), "r");

    if (fpipe == NULL){
        ok = false;
        cerr << "Error with pipe!" << endl;
        return "";
    }

    char line[256] = "";
    string last = "";
    while (fgets(line, sizeof(line), fpipe)){
        last = line;
        //if there is an error the board prints "Fatal Exception"
        if (last.find("Fatal") != string::npos){
            ok = false;
            cerr << "Fatal Exception encountered: " << last << endl;
            return "";
        }
    }

    _pclose(fpipe);
    return last;
}

bool ousb_pwm_freq(int pin, int value){
    string cmd = exec_name
        + " pwm-freq " + to_string(pin) + " " + to_string(value);
    bool ok;
    ousb_cmd(cmd, ok);
    return ok;
}

bool ousb_pwm_duty(int pin, int value){
    if (value < 0 || value > 100){
        return false;
    }
    string cmd = exec_name
        + " pwm " + to_string(pin) + " " + to_string(value);
    bool ok;
    ousb_cmd(cmd, ok);
    return ok;
}

int main(int argc, char *argv[]){
    if (argc != 2){
        cerr << "Usage: " << argv[0] << " [interger]" << endl;
        return 1;
    }
    

    return 0;
}