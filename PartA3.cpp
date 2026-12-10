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

bool invalid(const string& s){
    if (s.empty()) return true;
    for (char c : s) {
        if (c >= '0' && c <= '9') {
            return false;
        }
    }
    return true;
}

int ousb_read_adc(int port){
    //constructs command from function arguments
    if (port < 0 || port > 7){
        cerr << "ADC port must be 0-7" << endl;
        return -1;
    }

    string cmd = exec_name
        + " -r adc " + to_string(port);

    bool ok;
    string last_line = ousb_cmd(cmd, ok);
    if (!ok || invalid(last_line)) {
        cerr << "Cannot read adc value at port " << port << endl;
        return -1;
    }

    int res = atoi(last_line.c_str());
    if (res < 0 || res > 1023){
        cerr << "ADC read value invalid: " << res << endl;
        return -1;
    }
    return atoi(last_line.c_str());
}

bool ousb_set_freq(int pin, int value){
    string cmd = exec_name
        + " pwm-freq " + to_string(pin) + " " + to_string(value);
    bool ok;
    ousb_cmd(cmd, ok);
    return ok;
}

bool ousb_set_duty(int pin, int value){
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
    int adc_port;
    if (!(ss >> adc_port)){
        cerr << "Invalid number" << endl;
        return 1;
    }
    
    //Read from adc port <value> and print out the result
    int res = ousb_read_adc(adc_port);
    if (res == -1){
        cerr << "ADC read failed." << endl;
        return 1;
    } else {
        cout << "Read result from adc port " << adc_port << " : " << res << endl;
    }
    return 0;
}