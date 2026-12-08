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
        _pclose(fpipe);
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
            _pclose(fpipe);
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
        cerr << "Invalid duty percentage value!" << endl;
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
    
    stringstream ss(argv[1]);
    int value;
    if (!(ss >> value)){
        cerr << "Invalid number" << endl;
        return 1;
    }
    
    int pwm_channel = 1;
    //Set PWM1 frequency to 45Hz
    ousb_pwm_freq(pwm_channel, 45);
    //Set PWM1 duty cycle to input value = argv[1]%
    if (!(ousb_pwm_duty(pwm_channel, value))){
        return 1;
    }
    
    cout << "PWM1 set to 45Hz " << value << "%" << " duty value" << endl;
    return 0;
}