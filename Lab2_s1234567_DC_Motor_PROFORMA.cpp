/*====  Proforma : EEET2482_EEET2653 Lab Code Submission 2 DC Motor Control with OUSB =====
File version: 2026.001.0

Document Revision Details:		
	version: 2025.001.0 - Original version
	version: 2026.001.0 - Updated course codes and related document content for the Vietnam campus

PURPOSE:
This file is a proforma for the EEET2482_EEET2653 Laboratory Code 2 Submission. This file defines the
"Code Submission Functionality" portion of the assessment task. The total grade contribution
of lab Code Submission 2 is worth 10% of the available course grade.

You must extend this C++ program to cope with the functionality identified below in the GENERAL
SPECIFICATIONS, FUNCTIONAL REQURMENTS, ADVANCED FUNCTIONAL REQURMENTS and ERROR HANDLING Sections
within this document. It is highly recommended to complete the specifications/requirements in the
order that they appear in the text below. Additionally, you are required to define an OUSB Class
and use a OUSB Object to handle all OUSB functionality within your code solution. Code Submission
Functionality will be graded by the Autotester and be worth 70% of the grade for this assessment
item. The remaining 30% of will be derived from the quality of the code/class implementation as a
scaled value obtained from the functionality score. The description of the code quality component
can be found in the rubric for lab code submission 2 on Canvas.

As an example, if the code submission scores 70%, as graded by the autotester (for functionality) and
the OUSB class and pipe code are both implemented at HD level, then the final grade will be 70%. However,
if the OUSB class and pipe code are both implemented at NN level, the final grade for the assessment
will be 49% as the autotester grade only contributes to 70% of the assessment grade.

Note: You must submit your solution as part of this file, however you can delete the comments/specifications
in your final submission if you find it easier to work within this file. Please note that you should write
your solution within this file and submit this file with the correct naming convention as there are some
formatting features and libraries included in this proforma that the autotester is expecting. You can also
ignore this note and submit this file with the comments/specifications included with your solution.

OUSB USAGE:
All submissions will be tested using the OUSB Motor Simulator (ousbMotorSim.exe) that has been renamed
to: ousb.exe This is so all student can test their code using a version of the OUSB interface which
everyone has access too. However, DO NOT use the ousbMotorsim or ousbsim command as part of your pipe
code!!!  All pipe code must use the ousb command. If your code works with a Physical OUSB board (that
also has the correct motor drive circuit built) and you are only using the PORTB, PINC or ADC pin 5
(adc 5) commands it should work just as well with the simulator - However it is recommended that all
students check their code with the OUSB Motor Simulator prior to submission.

GOAL:
To write a C++ Windows Console Application in Visual Studio Code that controls a DC Motor (or circuit that
simulates a DC motor). You will go through 3 distinct steps to achieve speed control of a small DC
motor using Pulse Width Modulation. You solution should perform error checking inline with the
SPECIFICATIONS Section and take command line argument via argv[] array.

RESOURCES:
	1. Lecture and tutorial notes.
	2. Prescribed Text book and the "Teach Yourself C++ in 21 Days" PDF ebook.
	3. The Open-USB-IO Reference manual (PDF file on canvas under the "OUSB Board Resources" page)
	4. The ousbMotorSim.exe file on canvas, which will provide the simulated OUSB Board functionality
	   with the motor circuit connected between PWM1 and ADC0. However, you will need to rename the
	   ousbMotorSim.exe file to ousb.exe so that it replaces the real one ousb.exe interface application.

	   Note: If you have a physical OUSB board with the motor circuit built in the prototype area of the
	   board, you can do the whole assignment with the real ousb.exe interface file as long as you do not
	   use any other registers arguments other than: PORTB, PORTD PINC or ADC pin 5 (adc 5).

WARNINGS:
Avoid losing 10% by making sure the cout statement within the if (argc==1) code block in main()
correctly executes to print out your details: incorrect student number or email will
result in a penalty.

It is preferred that you include the 's' in front of your student number in the first token. Your email
address should be a valid email address based of your student number (with a leading 's' character ) in the
correct format with the correct rmit.edu.vn domain address structure as per general specification G2.

If your code, when run without any command line arguments, does not print out the correct cout
statement (with your details) to the console, you will lose a flat 10% off your final mark. That is,
if your code scores 54% and the cout information is incorrect your code will be reduced by a further
10% to a final mark of 44%.

Make sure you check the output of the if (argc==1) cout statement before you submit your final solution!!!!


SUBMISSION:
You will be required to rename this *.cpp to the following format:
	Lab2_s1234567.cpp
where the numbers 1234567 are your student number.

The file should then be uploaded via Canvas before the due date and time. You are only required
to upload this submission as a *.cpp file using the correct naming convention. No report is
required - only the *.cpp file which you have created.

Note: If you re-submit your solution to Canvas, it will be automatically be renamed with -1 or -2,
etc. attached to the end of your file. You can submit multiple times, however only your last
submission will count.

Note: 10 marks (i.e. 10% of available marks) per 24-hour period penalty will apply to late submissions
(inclusive of weekends and public holidays). Therefore if you submit 1 minutes late, a flat 10% mark 
penalty will be applied. Your last submission will be the file that is assessed and that submission
time will be used to determine the late penalty.   

MARKING:
Your code will not be modified at all and must compile as received. Code that fails to compile will
score 0%. Your code must use the ousb command in all the pipe commands. Penalties for late marks
and missing or erroneous if (argv==1) cout statements will be applied to the final mark generated
by the autotester. Lowest possible score is 0% - no negative marks.

Marking has several components-
	1. your code will be checked for functionality.
	2. your code will be tested with erroneous input.
	3. The P, A, and L commands will be tested using the auto-tester. The M command will not be tested.

PLAGIARISM:
The submission must be your code solution in its entirety. If your code is found to be similar to
another submission it will be investigated for possible Academic Misconduct. Please respect the
academic process and make sure your submission complies with RMIT's Student Conduct Policy. See:
https://www.rmit.edu.au/about/governance-and-management/policies/student-conduct-policy
*/
/*
BACKGROUND INFORMATION:

SCHEMATIC FOR COMMANDS P, A and L
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
The following circuitry has been already added to a standard Open-USB-IO board and included in the
ousbMotorSim.exe simulator. The autotester will use the ousbMotorSim.exe for all tests, however the
simulator file will be renamed to ousb.exe.

The circuit that is fabricated on the Physical OUSB Boards in the class laboratory sets and modelled
within the ousbMotorSim.exe simulator is provided below:

Your C++ Program     OUSB      .  Components Soldered onto Prototype Area
on the PC            Board     .
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~.~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
							   .
ousb J5 pin 37 ----->----------.->--+------------------+------------ (Ext DC Supply)
							   .    |                  |
							   .    |              .---+---. (motor is optional)
							   .   |"| 1kohm       | motor |
							   .   |_|  load       '---+---'
							   .    |                  |
							   .    +------------------+
ousb pwm 1 ...                 .    |      47 kohm
   |"|___|"|___| -->-- J5 -----.->--+---[\\\]---+
						pin 27 .                |
							   .        +-------+----+
							   .        |       |    | +
ousb adc 0 ...    --<-- J5 ----.-<------+      |"|  ===  10 uF
						pin 1  .          22   |_|   |
							   .          kohm  |    |
							   .                +----+-- J5 any even pin, 0v
							   .
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
This circuit is a simple control loop.

  * The OUSB Board uses the PWM command to generate a square wave on
	pin PB3 of the microprocessor,  which is connected to the LED3 (on PORTB),
	and to the inverting buffer which outputs on connector J5 pin 27.
	The command "ousb pwm-freq 1 ..." sets the frequency.
	The command "ousb pwm 1 ..." sets the duty cycle.
	Details can be found in chapter 6 of the Open-USB-IO manual.

  * When the PWM output goes high, LED3 is turned on and pin 27 of J5
	goes low thus pulling current through the load resistor (and the
	optional motor). When the PWM output goes low then LED3 is turned off,
	and pin 27 of J5 acts as an open circuit thus no current flows
	through the load resistor. The PWM runs at 46 Hz so the human eye
	cannot see LED flicker. The average current delivered to the load
	is roughly-
	   full_power_current * PWM_fraction_on_time

  * The 47 kohm resistor and 22 kohm resistor form a voltage divider-
	(Voltage on J5 pin 1) = (Voltage on J5 pin 27) * 22 / (22 + 47)
	The capacitor acts to smooth any voltage bumps from the square wave
	so J5 pin 1 sees a nice smooth voltage level, the resistors and
	capacitor thus form a low pass filter.

  * J5 pin 1 is connected to an analogue to digital converter on the board.
	This converts the voltage to a number,  0 means 0 volts, 1023 means
	+5v volts.

  * Your C++ program can act as a control loop which has the aim of getting
	the ADC read value to a desired target setting. Your code can set an
	initial PWM value, say 50%.  It can read the ADC value, if this does
	not match the target then the PWM duty cycle can be moved up or down
	1% at a time.  After several loops the ADC read value should be close
	to the target value.
*/
/*
___________________________________________________________________________________________
___ GENERAL SPECIFICATIONS (Mostly common to all three EEET2482_EEET2653 Laboratory Code Submissions):

G1.	You must rename your file to Lab2_s1234567.cpp, where s1234567 is your student number.
Your filename MUST NEVER EVER contain any spaces.  _under_score_is_Fine.
It is preferred that you include the 's' in front of your student number. Canvas will rename your
submission by adding a -1, -2 etc. if you resubmit your solution file - This is acceptable.

G2.	Edit the name/email address string in the main() function to your student number,
student email and student name.	The format of the student ID line is CSV (Comma Separated
Variables) with NO SPACES-
student_id,student_email,student_name
When the program is run without any operands i.e. simply the name of the executable such as:
Lab2_s1234567.exe
the program MUST print student ID string in Comma Separated Values (CSV) format with no
spaces. For example the following text should be outputted to the console updated with
your student details:
"1234567,s1234567@rmit.edu.vn,FirstName_LastName"


G3.	All outputs are a single error character or a numerical number, as specified by the
FUNCTIONAL REQURMENTS, followed by a linefeed ( endl or \n).

G4.	DO NOT add more than what is specified to the expected console output. Do NOT add
additional information, text or comments to the output console that are not defined within
the SPECIFICATIONS/FUNCTIONAL REQURMENTS.

G5.	DO NOT use 'cin', system("pause"), getchar(), gets(), etc. type functions. Do NOT ask
for user input from the keyboard. All input MUST be specified on the command line separated
by blank spaces (i.e. use the argv and argc input parameters).

G6. DO NOT use the characters:  * / \  : ^ ? in your command line arguments as your user
input. These are special character and may not be processed as expected, potentially
resulting in undefined behaviour of your program.

G7. All input MUST be specified on the command line separated by blank spaces (i.e. use
the argc and argv[] input parameters). All input and output is case sensitive.

G8.	You should use the Integrated Debugging Environment (IDE) to change input arguments during
the development process.

G9.	When your code exits the 'main()' function using the 'return' command, you MUST
use zero as the return value. This requirement is for exiting the 'main()' function ONLY.
A return value other than zero will indicate that something went wrong to the autotester and
no marks will be awarded.

G10. User-defined functions and/or class declarations must be written before the 'main()'
function. This is a requirement of the Autotester and failure to do so will result in your code
scoring 0% as it will not be compiled correctly by the autotester. Do NOT put any functions/class
definitions after the 'main()' function or modify the comments and blank lines at the end of this
file.

G11. You MUST run this file as part of a Project - No other *.cpp or *.h files should be added
to your solution.

G12. You are not permitted to add any other #includes statements to your solution. The only
libraries permitted to be used are the ones predefined in this file.

G13. Under no circumstances is your code solution to contain any go_to labels - Please note that
the '_' has been added to this description so that this file does not flag the Autotester. Code that
contains go_to label like syntax will score 0% and will be treated as code that does not compile.

G14. Under no circumstances is your code solution to contain any exit_(0) type functions. 
Please note that the '_' has been added to this description so that this file does not flag the
Autotester. Your solution must always exit with a return 0; in main(). Code that contains
exit_(0); label like syntax will score 0% and will be treated as code that does not compile.

G15. Under no circumstances is your code solution to contain an infinite loop constructs within it.
For example usage of while(1), for(int i; ; i++) or anything similar is not permitted. Code that
contains an infinite loop will result in a score of 0% for your assessment submission and will be
treated as code that does not compile.

G16. Under no circumstances is your code solution to contain any S_l_e_e_p() or D_e_l_a_y() like
statements - Please note that the '_' has been added to this description so that this file does not
flag the Autotester. You can use such statements during your development, however you must remove
delays or sleeps from your code prior to submission. This is important, as the Autotester will only
give your solution a limited number of seconds to complete (i.e. return 0 in main()). Failure for
your code to complete the required operation/s within the allotted execution window will result in
the Autotester scoring your code 0 marks for that test. To test if your code will execute in the
allotted execution window, check that it completes within a similar time frame as the provided sample
binary.

G17. Under no circumstances is your code solution to contain any characters from the extended ASCII
character set or International typeset characters.  Although such characters may compile under a normal
system, they will result in your code potentially not compiling under the Autotester environment.
Therefore, please ensure that you only use characters: a ...  z, A ... Z, 0 ... 9 as your variable
and function names or within any literal strings defined within your code.	Literal strings can
contain '.', '_', '-', and other basic symbols.

G18. All output to console should be directed to the standard console (stdout) via cout. Do not use
cerr or clog to print to the console.

G19. The file you submit must compile without issues as a self contained *.cpp file. Code that 
does not compile will be graded as a non-negotiable zero mark.

G20. All binary numbers within this document have the prefix 0b. This notation is not C++
compliant (depending on the C++ version), however is used to avoid confusion between decimal,
hexadecimal and binary number formats within the description and specification provided in
this document. For example the number 10 in decimal could be written as 0xA in hexadecimal
or 0b1010 in binary. It can equally be written with leading zeroes such as: 0x0A or
0b00001010. For output to the console screen you should only ever display the numerical
characters only and omit the 0x or 0b prefixes (unless it is specifically requested).

### The following are GENERAL SPECIFICATIONS that relate to the OUSB Board (Simulator) ###

G21. Do NOT attempt to read/write to any other OUSB Board IO port other than PORTB 0-7, PINC 0-7,
PORTD bits PD0-PD1 and PD3-PD6 (PD2 and PD7 on PORTD should remain untouched) ADC pins 0, 5 and 6
and the PWM pin 1. Other pins on the OUSB board are reserved for the autotester, RS-232 port and
the USB interface back to the computer, or are not supported by the OUSB Simulator.

G22. If an error (as per the definition in this specification) occurs, then the value on
the simulated OUSB LEDs must not to be updated.

G23. All numerical values read from / written to the OUSB Board are considered to be unsigned
and are between 0 and 255 (inclusive), except the ADC values which are 0 to 1023. You as the
programmer must ensure that you construct and send correctly formed OUSB commands to the OUSB
board via a file pipe, as well as read back the correct values.

G24. Do not attempt to read/write to any other OUSB Board IO port other than PORTB, PORTD, PINC
or the ADC pins.

G25. The conversion to binary must occur in your code, not by using the -b switch as part
of the OUSB.exe application. The '-b' flag will not be supported by the AutoTester.
_________________________________________________________________________________________________
*/
/*

SPECIFICATIONS/FUNCTIONAL REQURMENTS FOR COMMANDS P, A , and L:
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
The P command just sets the PWM duty cycle, the A command reads the
analogue voltage at either pin 0, 5 or 6 (ADC0 is connected to J5 pin 1).
The L command puts these two together to form a control loop.

  * In general, detect errors in the order they are listed below and respond
	as required.

  * The command line may have no input argument parameters and the program will
	identify who you are. See the if(argc==1) cout statement after main().
	If you make a mistake here your mark will be reduced by a flat 10%.
	Your solution should then exit with return 0;
	Check this as your last test before making your final submission.

	Format of string is "studentNumber,student_email,student_name". Student
	number should not have the leading 's' and Email must be correct form as
	in the following example:
	cout << "2345678,s2345678@rmit.edu.vn,FirstName_LastName" << endl;

  * Apart from the case where no input parameters are defined, If there is not
	exactly two input argument parameters after the program name, then the output
	shall be the single character 'E' then a newline and exit with return 0;

Example 1:
If your solution is executed with the following input argument:
	Lab2_s1234567.exe 250
Your solution should detect that the incorrect number of input argument as been passed and it will print the following line:
E
Nothing other than 'E' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.	
	
Example 2:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe P 30 400
Your solution should detect that the incorrect number of input argument as been passed and it will print the following line:
E
Nothing other than 'E' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.	
		

  * The first parameter may only be one of the following letters 'P', 'A',
	or 'L' (or 'M' - which is optional and will not be tested by the autotester).
	If it is anything else the output shall be the single character 'I' followed
	by a newline and exit with return 0;

	NOTE: The Letter M will NOT be tested, so your program can accept
	the M command - this can be used to help debug your L command by outputting
	extra text to the console during operation.

  * If the first parameter is 'P', then take the second parameter
	as the duty cycle, which must be an integer between 0 and 100 inclusive.
	If there is a problem, output the single letter (lower case) 'p'
	then a newline and exit by returning 0. If there is no problems,
	send commands to the OUSB Board (simulator) to set the frequency
	to 46 Hz, and the duty cycle to the value defined by the second
	parameter. The program must then output the duty cycle value to
	the console followed by a newline and exit with return 0;

Example 3:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe P 50
Your solution should set the PWM 1 frequency to to 46Hz and then set the duty cycle to 50%.
If no issues occur then it should print the following line to the console:
50
Nothing other than the text in the above line should appear on the console and your solution
should return 0; and exit.

Example 4:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe P -50
Your solution should detect that the second input argument is invalid and it will print the following line:
p
Nothing other than 'p' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.

Example 5:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe P
Your solution should detect that the incorrect number of input argument as been passed and it will print the following line:
E
Nothing other than 'E' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.

Example 6:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe Y 60
Your solution should detect that first input argument is invalid and it will print the following line:
I
Nothing other than 'I' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.


  * If the first parameter is 'A', then the second parameter should
	be an ADC channel number 0, 5, or 6. No other values should be
	accepted. If there is a problem with the second input argument, output
	the character 'a' and then newline and exit by returning 0. If the ADC
	channel selected is valid then use the 'ousb -r adc' command to read
	the voltage and print the the value to the console followed by a
	newline and exit with return 0;
	
Example 7:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe A
Your solution should detect that the incorrect number of input argument as been passed and it will print the following line:
E
Nothing other than 'E' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.	
	
Example 8:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe A 2
Your solution should detect that the second input argument is invalid and it will print the following line:
a
Nothing other than 'a' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.		
	
Example 9:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe A 5
Your solution should read the 10-bit ADC value and display it to the console as an integer between 0 and 1023
followed by a newline and exit with return 0;


Example 10 (Murphy's law error example):
If your solution is executed with the following input arguments where an invalid value from the OUSB Board
is return as part of the programs algorithm (i.e. the p_ADC0.txt file contains the line "102a" or "1255"):
	Lab2_s1234567.exe A 0
Your solution should read the expected 10-bit ADC value and determine that the value return by the ADC
subsystem is not a valid number between 0 and above 1023 or is an invalid number/character and it will
print the following line:
Z
Nothing other than 'Z' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.	



  * If the first parameter is 'L', then the second parameter must be
	the target ADC read value that the control loop is trying to
	achieve. The second parameter must be between a valid integer between
	0 and 1023 inclusive. If there is a problem, output the single letter
	'l' (lower case L) followed by a newline and exit with return 0;

	This command implements the control loop:
	  - Before the loop starts you must set the PWM frequency
		to 46 Hz.
	  - The loop shall have no more than 60 iterations for L command.
	  - Your code can exit once it reaches the desired duty cycle or it
		can continue on with the loop until it reaches the max loop count
		of 60. Your solution will be given a window of time to achieve
		the desired operation and finish the loop. It is a personal
		design choice to exit the loop early or continue bouncing around
		the correct target value - Just make sure the loop finishes
		within the 60 second maximum run time.
	  - On the first loop the PWM duty cycle should be set to 50%.
	  - After setting the PWM duty cycle then you must read ADC 0.
		If the value read does not match the target value then
		the next PWM duty cycle may be set to +1 or -1 of
		its current value.
	  - The PWM duty cycle must remain between 0 and 100 inclusive.
	  - When your loop terminates you must print out the last
		PWM duty cycle you sent in the PWM command (just the number,
		no % symbol) followed by a newline and exit with return 0;
		Do not print out any other characters to the console.
	  - Do not issue any more "ousb" commands when the loop terminates
		so the PWM is left working. The autotester will read the board
		to determine if your program has achieved the correct control
		value.
	  - Your code MUST NOT run for more than 60 seconds in total,
		therefore you must remove any S_l_e_e_p() like statements inside
		the control loop prior to submission. If you code does run for
		more than 60 seconds the autotester will terminate your code and
    	mark that test with 0 (zero) marks.

Example 11:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe L
Your solution should detect that the incorrect number of input argument as been passed and it will print the following line:
E
Nothing other than 'E' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.	
	
Example 12:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe L 2000
Your solution should detect that the second input argument is invalid and it will print the following line:
l
Nothing other than 'l' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.		
	
Example 13:
If your solution is executed with the following input arguments:
	Lab2_s1234567.exe L 10
Your solution should set the PWM 1 frequency to to 46Hz and then set the duty cycle to 50%. Then it should
compare the target ADC value to the actual ADC value and adjust the PWM Duty cycle value within a loop
until it reaches the desired value - the loop should have a maximum of 60 iterations. At the end of the
loop (or once the desired value has been reached) you code should display final PWM value as an integer
value between 0 and 100. In this example, if no issues occur then your solution should print the following
line to the console:
100
Nothing other than '100' will appear on the console and your solution should return 0; and exit without
making any further modifications to the PWM registers on the OUSB Board.

Example 14 (Murphy's law error example):
If your solution is executed with the following input arguments where an invalid value from the OUSB Board
is return as part of the programs algorithm (i.e. the p_ADC0.txt file contains the line "102a" or "1255"):
	Lab2_s1234567.exe L 30
As part of your solution, it should read the expected 10-bit ADC value and determine that the value return by
the ADC subsystem is not a valid number between 0 and above 1023 or is an invalid number/character and it will
print the following line:
Z
Nothing other than 'Z' will appear on the console and your solution should return 0; and exit. No modification
of the OUSB Board's PORTB or PWM registers should occur.	




  * If the first parameter is 'M', it is recommended that you code do
	exactly what is defined for the 'L' command, however extra detail can
	displayed to the console. The autotester will not test any vectors
	with 'M' as the first input argument, so this is an optional input
	argument that is only provided for the purpose of debug, etc.
	See the next section titled "M Command Recommendations" for further
	details.


  * ANYTHING ELSE THAT CAN GO WRONG (MURPHY'S LAW TEST)
	If there are any other kinds of errors not covered here, the output shall
	be 'Z'. That is: anything else that can possibly go wrong and has not be
	explicitly tested for or covered under the tests above.
	For example:
		- no OUSB board connection.
		- disconnection during operation
		- HW dead.
		- OUSB Simulator returns an unexpected value
		- ???? anything else Murphy can dream up.
		- everything that has not been covered elsewhere is Murphy's domain.

	Note: The OUSB.exe will give a message "Fatal Exception" if the board is
	not connected or is disconnected during normal operation. This message
	should NOT be returned by your code. The only output your code should give
	is the single character: 'Z', followed by a new line and then it should
	return 0 and exit.

  * Error precedence:
	The order of errors can theoretically be checked in any order, however if
	multiple errors	occur during a program execution event, your program should
	only display one error code	followed by a newline character and then exit
	(with a return 0). The displayed error codes to the console window should
	occur in this order:

		'E' - Incorrect number of input command line argument
		'I' - Incorrect input command line argument for first parameter (only
			  accept letters P, A, or L or M - M is optional)
		'a'	- Invalid ADC channel number
		'p' - Invalid duty cycle value
		'l' - Invalid target ADC value
		'Z' - MURPHY'S LAW (undefined error)

	Therefore, if an invalid numerical input argument parameters (e.g. operand 2)
	with an invalid first operand are passed to the program, the first error code
	should be displayed to the console,	which in this case would be 'I'.
	Displaying 'a', 'p' 'l' or 'm' would be result in a loss of marks.


~~~~~~~~~~~~~~~~~~~~~~~~  M Command Recommendations  ~~~~~~~~~~~~~~~~~~~~~~

	'M' command is NOT TESTED for by AUTOTESTER
	
	Note: As the 'M' command is not tested by the autotester, you can output
	debug text for each loop iteration as well as include a Sleep(200);
	statement in the loop to slow the process down to replicate how the sample
	binary works for the 'M' command.

SPECIFIC Recommendations for COMMAND 'M'
 -  This command is not implemented for the Autotester. M will not be tested
	for and can be used as a user defined command to debug the L command, etc.

	The M command is a control loop very much like the L command, except you
	can display debug data for each of the loop cycles.

  *	If connecting a motor, the motor must be rated at no more than 500 mA
	even if stalled. The plug pack may be up to 12 volts and may be the
	cheaper "unregulated" type. The plug pack must plug into the DC socket
	on the OUSB Board. If required, the pin jumpers need to be correctly
	installed,(as this depends on the version of the OUSB Board you have).

  * The M command is much like the L command, however the loop can run
	forever or until control-C is pushed from the keyboard. Start creating
	the	code with a cut and paste of the L command, as there are only a
	few changes that need to be made.  The Autotester will NOT test
	the M command!

  * At the end of each loop iteration, you might want to print a line like
	this:
			Loop# ww,  ADC target= xx,  ADC read yy,  PWM zz

	where ww, xx, yy and zz are numbers.


  * To test your motor control program, start with a target value
	of ~ 100 and start your program-
	  myProgram.exe M 100

	This should give you a PWM value of about 75 % depending or circuit
	component values and motor characteristics.

  * Now put your finger on the motor spindle to slow it down.
	Note the PWM duty cycle go up.
	Remove your finger and note the PWM value go down again.
	Hit ctrl-C to stop your program.

  * Now set the motor going using the PWM value noted above.
	  myProgram.exe P PWM_value
	Now apply you finger to the spindle and note that it
	slows down much more than when using your M command.

  * If you get this far congratulations you have achieved basic
	speed control of a DC motor!

  * If the motor is left going after a command and is annoying just
	hit the reset switch on the OUSB Board to stop it.

NOTE: Unfortunately, without a motor connected to a physical
board you will not be able to see the full control aspects
of your program as the circuit characteristics change under transient
load conditions.  The Simulator only has the static circuit characteristics
loaded into it.

~~~~~~~~~~~~~~~~~~~ End of - M Command Recommendations  ~~~~~~~~~~~~~~~~~~
*/

/*
ADVANCED FUNCTIONAL REQURMENTS FOR COMMANDS P and L (optionally M):
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

As an extension to the above specifications/requirements, the PWM value should
also be displayed on the LEDs connected to PORTB for the P and L commands under
normal operation. However, as PORTB PB3 (bit 3) is utilised by the PWM circuitry,
the PWM value (0 to 100 in decimal) will need to be encoded using the remaining
bits of PORTB, which are PB0 to PB2 and PB4 to PB7. As the number of bits available
are awkwardly arranged, the PWM value will need to be converted to a hexadecimal
value between 0x00 and 0x64, and the digit in the "sixteens" place will be
represented on bits PB0-PB2, with the digit in the "ones" place represented on
bits PB4-PB7. As only 3 bits can be used for the "sixteens" digit, a maximum value
of 0x7F (127) can be represented which is enough to cover the PMW range of 0 to 100
(or 0x00 to 0x64 in hexadecimal).

Every time the PMW duty cycle is updated, the encoded PWM value should be displayed
to PORTB. Therefore, as an example, if the PWM value is to be set to 90%, PORTB
should have the value 165 (0xA5) written to it. To achieve this, the PMW value of 90
should be converted to hexadecimal (0x5A) and the '5' in the "sixteens" place should
be represented on bits PB0-PB2, thus switching on bits PB0 and PB2. The 'A' in the 
"ones" place will then need to be left shifted 4 places so that it can be displayed
on bits PB4-PB7, hence switching on bits PB5 and PB7. If the conversion and bit
manipulation has been completed correctly, the resulting value on PORTB will be 165.
It should be noted that PB3 will also appear to be switched on as the PWM value will
be 90%, however PB3 will not be actively switched on by the PORTB circuitry.

Similarly, if a PWM value of 9 is required, PB3 will be very dimly switched on by the
PWM circuitry operating at a duty cycle of 9% and bits PB4 and PB7 will be switched
on by the PORTB register circuitry as PORTB will have the value 144 written to it
(which is the value 9 left shifted 4 places).

HINT: Use the sample binary with the arguments "P 90" and "P 9" on a physical OUSB
Board to visuals the above examples. You might need to consult the notes on bit-wise
operations and string manipulation to write the algorithm to complete the above
requirements. If using the simulator, the above is also possible, however it is not
as intuitive if actually using a physical OUSB board. When running the L command, you
the values on PORTB will actively show your solution tracking to the desired PWM value.

HINT: The autotester will test the behaviour of PORTB for the P and L commands,
however a no more than 20% of the available functionality marks will be dedicated to
the ADVANCED FUNCTIONAL REQURMENTS regarding the PWM value being represented on PORTB.

*/

/*

HELPFUL HINTS
~~~~~~~~~~~~~~~
  * Regardless of if you are using a physical OUSB Board with motor drive
	circuit or the ousbMotorSim.exe simulator, you should start by working out
	the maximum and minimum values the ADC will see.  For instance, given
	your program name is named myProgram.exe try-

	  myProgram.exe P 100  // motor at full.
	  myProgram.exe A 0    // read ADC 0 value.

	  myProgram.exe P 50   // motor at 50% speed.
	  myProgram.exe A 0    // read ADC 0 value.

	  myProgram.exe P 0    // motor stopped.
	  myProgram.exe A 0    // read ADC 0 value.

  * To thoroughly test your program hit the reset switch on
	OUSB Board and then run your program.  This will ensure you
	have initialized the board properly. If using the simulator, you
	can do the same by deleting the PWM1.txt and the p_ADC0.txt files.

  * Debugging the L (or M) command could be difficult and it is strongly
	suggested that during the development of your code you print
	out a line of information at the end of the loop:
	  Loop# ww,  ADC target= xx,  ADC read yy,  PWM zz
	where ww, xx, yy and zz are numbers.
	For the L command, make sure you remove or comment out this code
	before submitting!

  * If your loop saturates the PWM at 0% or 100% try swapping the
	sign when you do a +- 1% change to the PWM.
	Also try changing the target value.  See the M command for
	choosing a workable target for the ADC read value.
	Note how to work out the range of achievable ADC values
	described above.

  * Make sure that every time your code opens a pipe that it closes
	the pipe. Failure to do this could result in a memory leak
	and your code might not pass the autotester tests.
	
  *	Only attempt the ADVANCED FUNCTIONAL REQURMENTS once you have
    the P and L (optional M) commands working as intended. It is
	better to develop your solution with a physical OUSB Board as
	PORTB provides visual feedback of the PWM value, however make
	sure you also test your code with the ousbMotorSim.exe renamed
	as ousb.exe


EXTENSION WORK AND THOUGHTS
~~~~~~~~~~~~~~~~~~~~~~~~~~~~
  Read this section if you are interested in motor control.

  * DC motors with permanent magnet fields turn into generators when
	the power is removed and they are still moving.
	With a 46 Hz PWM the off period is small and the motor
	doesn't slow down and so it becomes a generator.

  * Brushed DC motors in motor mode, and especially in generator
	mode, create lots of electrical noise on the power supply.
	If the motor runs from the same supply at the microprocessor
	then the microprocessor could suffer a glitch and crash.

  * If you have used SPICE, try simulating the 2 resistors and
	capacitor to see how the PWM square wave is turned into
	a smooth waveform.

  * The L and M commands use the voltage on J5 pin 1 as a measure
	of speed. A better measure is the voltage across the motor during
	its off period when the motor is acting as a generator.
	If good speed control is desired this will give a better
	result.  Both methods are imperfect but give a useful level
	of speed control. Can you work out how to calculate the voltage
	across the motor in generator mode?  Can you code it?

  * The PWM drive pin used is PB3 but buffered by an Open-Collector
	transistor (Google this term) that is a component on the OUSB Board.
	The open collector acts like a switch and can be either a short to
	zero volts or an open circuit. The open collector used can cope
	with 500mA and up to 50 volts. OUSB Board has 7 of these and can
	be used to drive a variety of motors and other devices.

  * The voltage spikes from the motor could destroy the ADC input pin
	on the microprocessor if it were directly connected to it. The
	47 kohm resistor acts as a current limit, and the capacitor helps
	to smooth out the spikes into a small bump.

  * See the following web links to learn more-
	  http://en.wikipedia.org/wiki/Electric_motor
	  http://en.wikipedia.org/wiki/Brushed_DC_electric_motor
	  http://tldp.org/LDP/LGNET/179/radcliffe.html
	   ( Note the control loop in the article above will not
		 meet the requirements of this lab, do not use it.)

___________________________________________________________________________________________
___ GENERAL INFORMATION AND HINTS:

- This program must be in one file named Lab2_s1234567.cpp where 1234567 is your
student number. Your filename MUST NEVER EVER contain any spaces.  _under_score_is_Fine.

- When text output is required you must generate EXACTLY that
output and no other output.  For Testple-
Specified output: "p"     Actual program output: "P"       Result: zero marks.
Specified output: "RX"    Actual program output: "Got RX"  Result: zero marks.
Specified output: "RX"    Actual program output: " RX"     Result: zero marks.

- Use debug mode and a breakpoint at the return statement prior to program finish in main.

- What string conversion routines do you know that convert strings to numbers?
Look carefully as they will be needed to convert a command line parameter to a number and
also check for errors.

- Most conversion routines do have inbuilt error checking - USE IT !!!
That means: test for the error condition and take some action if the error is true.
If that means more than 70% of your code is error checking, then that's
the way it has to be.

- Tackle the easiest tasks first and build your program up in stages. The easiest tasks are
are normally the first tasks mentioned. Therefore has you get down to the last few tasks these
are the tasks that can trip you up or lead to issues if you have not designed your code
with an adequate structure to handle all the possible issues and combinations.

- Your mark will result from testing your program against a whole range of inputs. The secret to
getting a good mark is to carefully analyse all possible errors and odd situations BEFORE you
write the code so read the proforma VERY carefully. Ensure in each circumstance you can detect
the error or condition and report the appropriate result. Hint: write test cases before you
write any code.

- General OUSB commands that might be useful:
To read the value at port B:					ousb -r io portb
To write 20 to port B:  						ousb -r io portb 20
To write 16 to port D:  						ousb -r io portd 16
To read the value of the DIP switches (pinc):	ousb -r io pinc
To read the potentiometer (ADC5):				ousb -r adc 5
To set pwm-freq to 45Hz on pin 1:				ousb -r pwm-freq 1 45
To set pwm duty cycle to 50% on pin 1:			ousb -r pwm 1 50

- Description of _itoa_s() library function - Converts an integer to a string.
Prototype:
		   errno_t _itoa_s(int value, char *buffer, int radix);
Parameters:
[in] value   - Number to be converted.
[out] buffer - buffer is filled with the result of the conversions a C string.
[in]  radix  - Base of value, which must be in the range of 2-36.
Return Value - Zero if successful; an error code on failure.


- Description of strcpy_s() library function - Copies a C string.
Prototype:
		   errno_t strcpy_s(char *strDestination, const char *strSource);
Parameters:
strDestination - Location of the destination string buffer.
strSource      - Null-terminated source string buffer.
Return Value   - Zero if successful; an error code on failure.


- Description of strcat_s() library function - Appends a C string.
Prototype:
		   errno_t strcat_s(char *strDestination, const char *strSource);
Parameters:
strDestination - Null-terminated destination string buffer.
strSource      - Null-terminated source string buffer.
Return Value   - Zero if successful; an error code on failure.


- The following code is the syntax required to open a pipe to the device.
It may / may not include all of the necessary code to complete the task.

//----Start of template standalone .cpp file--------------------------------------------

#include <iostream>
#define Debug 1  			// set debug to ON
using namespace std;
int main(int argc, char* argv[])
{
	char command[256] = {};
	strcpy_s(command, "ousb -r io PORTB 20"); // command to write 20 to OUSB board

	if (Debug) cout << "DEBUG :" << command << endl; // print out OUSB data for debug purposes

	FILE *fpipe;
	char line[250] = {}; // size of Line should be smaller than command

	fpipe = (FILE*)_popen(command, "r");    // attempt to open pipe and execute a command
	if (fpipe != NULL)					   // check that the pipe opened correctly
	{
		while (fgets(line, sizeof(line), fpipe))
		{   // do nothing here, or print out debug data
			if (Debug) cout << "DEBUG :" << line ; // print out OUSB data for debug purposes
		}
		_pclose(fpipe);   // close pipe
	}
	else cout << "Error, problems with pipe!\n";

	// do something with the value returned by the OUSB board, eg:
	unsigned short portb = (unsigned short)atoi(line); // convert from char array to unsigned short
	if (Debug) cout << "DEBUG :" << "value = " << portb << endl;

	return 0;
}
//----End of template standalone .cpp file----------------------------------------------
____________________________________________________________________________________________
*/
// These are the libraries you are allowed to use to write your solution. Do not add any
// additional libraries as the auto-tester will be locked down to the following:
#include <iostream>
#include <cstdlib>
#include <time.h>
#include <math.h>
#include <errno.h>   
#include <string>
#include <sstream>
#include <fstream>
#include <windows.h> // keep it here, just in case.
// Do NOT Add or remove any #include statements to this project!!
// All library functions required should be covered by the above
// include list. Do not add a *.h file for this project as all your
// code should be included in this file.

using namespace std;
const double MAXRANGE = 255;
const double MINRANGE = 0;

const unsigned int NUM_CYCLES = 50;
const unsigned int PWM_STEP = 1;

// optional: The class data members and methods within the provided OUSB class are provided
//           as examples. The names of the data members and methods can be changed. The requirement is
//           that the class tag names (i.e. OUSB) is not changed.
  
class OUSB 			// Do NOT change class tag name
{
private:
	 // Example of data members (These can be changed....)
	unsigned short PORTA;
	unsigned short PORTB;
	unsigned short PWM;
	unsigned short PWMfreq;

	 // Example of class Interface methods (These can be changed....)
	unsigned short runOUSBcommand(string *command);

public:
	OUSB() {;}  // Constructor: Remember to define this else it won't compile

	 // Example of Interface methods (These can be changed....)
	unsigned short readPWM(unsigned short pinNumber);
	unsigned short readPWMfreq(unsigned short pinNumber);

	unsigned short writePWM(unsigned short pinNumber, unsigned short PWMvalue);
	unsigned short writePWMfreq(unsigned short pinNumber, unsigned short FREQvalue);
	
	unsigned short readPORTB();
	unsigned short writePORTB(unsigned short newValue);

	unsigned short readPORTA(unsigned short pinNumber);
};
// NOTE:
//    - OUSB Class methods can come directly after the OUSB class declaration
//    - They should be defined below the OUSB class 
//    - All code must be in this file (ie. no separate *.h files for autotester)

//   OUSB class methods can go here ...




// All functions to be defined below and above main()  - NO exceptions !!!  Do NOT
// define function below main() as your code will fail to compile in the auto-tester.



// WRITE YOUR FUNCTION PROTOTYPES HERE (OPTIONAL, however if you write lots of functions
// having a prototype list will mean that they can be written in any order)



// WRITE ANY USER DEFINED FUNCTIONS HERE (optional)



// all function definitions and prototypes to be defined above this line
int main(int argc, char* argv[])
{
	// ALL CODE (excluding variable declarations) MUST come after the following 'if' statement
	if (argc == 1)
	{
		// When run with just the program name (no parameters) your code  MUST print 
		// student ID string in Comma Separated Version (CSV) format. i.e.
		// "studentNumber,student_email,student_name"
		// eg: "2345678,s2345678@rmit.edu.vn,FirstName_LastName"

		// Edit string below: eg: "studentNumber,student_email,student_name"
		cout << "2245678,s2245678@rmit.edu.vn,FirstName_LastName" << endl;

		// Failure of your program to do this cout statement correctly will result in a
		// flat 10% marks penalty!

		// The convention is to return Zero to signal NO ERRORS, if you change it the AutoTester will
		//assume you have made some major error.  Leave it as zero.
		return 0;
	}

	//--- START YOUR CODE HERE - After you have modified the above cout statement with your details.






		// The convention is to return Zero to signal NO ERRORS, if you change it the AutoTester will
		// assume you have made some major error.  Leave it as zero.
	return 0;
}
// No code to be placed below this line - all functions to be defined above main() function.
// End of File  - DO NOT Modify this line or anything below this line



