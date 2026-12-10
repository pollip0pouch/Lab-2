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
const string exec_name = "ousb";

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

bool ADC0_set_loop(int target, int &duty, int freq = 46){
    //ADC0 corresponds to PWM1
    if (target < 0 || target > 1023){
        cerr << "Target ADC0 value out of range" << endl;
        return false;
    }

    const int adc = 0, pwm = 1;
    duty = 50;

    if (!(ousb_set_freq(pwm,freq)) || !(ousb_set_duty(pwm,duty))){
        //theres already an cerr from the called functions
        return false;
    }
    cout << "Beginning loop, target ADC: " << target << endl;
    for (int i = 0; i < 60; i++){
        int adc_read = ousb_read_adc(adc);
        if (adc_read == -1){
            cerr << "Failed to read ADC on iteration" << i << endl;
            return false;
        }

        cout << "Loop #" << i << ", ADC read " << adc_read << ", Current duty%:" << duty << endl;
        
        if (adc_read > target) duty = (std::min)(duty+1, 100);
        else if (adc_read < target) duty = (std::max)(duty-1, 0);
        else return 1;

        if (!ousb_set_duty(pwm,duty)){
            cerr << "Failed to write PWM duty on iteration" << i << endl;
            return false;
        }        
    }
    
    return true;
}

int main(int argc, char *argv[]){
    if (argc != 3){
        cerr << "Usage: \n" 
        << "To set PWM1 duty cycle: " << argv[0] << " P [duty%]\n" 
        << "To read from ADC port: " << argv[0] << " A [port]\n" 
        << "To attempt to ADC0 to a target value: " << argv[0] << " L [value]" << endl;
        return 1;
    }
    
    stringstream ss1(argv[1]);
    stringstream ss2(argv[2]);

    int value;
    char mode = argv[1][0];
    string valid = "PAL";
    //IF argv[1] has length 1  OR mode character not in "PA"
    if (strlen(argv[1]) != 1 || (valid.find(mode) == string::npos)){
        cerr << "Invalid parameter" << endl;
        return 1;
    }
    if (!(ss2 >> value)){ 
        cerr << "Invalid number" << endl;
        return 1;
    }
    
    switch(mode){
        case 'P':{
            int pwm_channel = 1;
            //Set PWM1 frequency to 45Hz
            ousb_set_freq(pwm_channel, 45);
            //Set PWM1 duty cycle to input value
            if (!ousb_set_duty(pwm_channel, value)){
                return 1;
            }
            cout << "PWM1 set to 45Hz " << value << "%" << " duty value" << endl;
            break;
        }
        case 'A':{
            //Read from adc port <value>
            int res = ousb_read_adc(value);
            //It will cerr here on top of the cerr in the ousb_read_adc(value) function
            if (res == -1){
                cerr << "ADC read failed." << endl;
                return 1;
            //print out result nicely
            } else {
                cout << "Read result from adc port " << value << " : " << res << endl;
            }
            break;
        }
        case 'L':{
            int duty;
            //Attempt to set ADC0 to input value
            if (!ADC0_set_loop(value, duty)){
                //theres already an error print from the function
                return 1;
            }
            cout << "Final duty cycle set: " << duty << endl;
            break;
        }
    }

    return 0;
}