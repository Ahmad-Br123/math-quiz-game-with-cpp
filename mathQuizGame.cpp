#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

enum enLevel { easy = 1, medium = 2, hard = 3, mix = 4 };
enum enOperation {sum =1, sub =2, multiply =3, devide =4, mixx =5};

struct stMathData {
	enLevel levelOp;
	enOperation operationOp;
	short number =0;
	bool isCorrect = false;

};
struct stNumbersInOP {
	int number1 = 0;
	int number2 = 0;
};

int getRandomValue(int from,int to) {
	return rand() % (to - from + 1) + from;
}

enLevel readUserLevel() {
	do{
int level = 0;
	cout << " what level do you want to play?easy[1] ,medium[2], hard[3],mix[4] \n";
	cin >> level;
}while(level < 1 || level > 4);
	return (enLevel)level;
}

enOperation readTheOperationTheUserWant() {
	do{int operation = 0;
	cout << "what operation do you want to play with ? sum[1] ,sub[2], multiply[3], devide[4],mix[5] \n";
	cin >> operation;
}while(operation < 1 || operation > 5);
	return (enOperation)operation;
}

int howManyQuestion() {
	int number = 0;
	cout << "how many question do you want to be asked ? \n";
	cin >> number;
	return number;
}

int getAnswer() {
	int answer =0;
	cout << "write the right answer right now \n";
	cin >>answer;
	return answer;
}

int addOp(stNumbersInOP numbers) {
	return  numbers.number1 + numbers.number2;
}

int subtractOp(stNumbersInOP numbers) {
	return  numbers.number1 - numbers.number2;
}

int multiplyOp(stNumbersInOP numbers) {
	return  numbers.number1 * numbers.number2;
}

int devideOp(stNumbersInOP numbers) {
	return  numbers.number1 / numbers.number2;
}



stNumbersInOP generateTheNumber(enLevel level) {
	stNumbersInOP numbers;
	switch (level) {
	case enLevel::easy:
		numbers.number1 = getRandomValue(1, 10);
		numbers.number2 = getRandomValue(1, 10);
		break;
	case enLevel::medium:
		numbers.number1 = getRandomValue(1, 40);
		numbers.number2 = getRandomValue(1, 40);
		break;
	case enLevel::hard:
		numbers.number1 = getRandomValue(70, 100);
		numbers.number2 = getRandomValue(70, 100);
		break;
	case enLevel::mix:
		numbers.number1 = getRandomValue(1, 100);
		numbers.number2 = getRandomValue(1, 100);
		break;
	}

	return numbers;

}

void genrateQuestion(stNumbersInOP numbers,enOperation op) {
	switch(op) {
	case enOperation::sum:
		cout << "the sum of :" << numbers.number1 << " & " << numbers.number2 << endl;
		break;
	case enOperation::sub:
		cout << "the sub of :" << numbers.number1 << " & " << numbers.number2 << endl;
		break;
	case enOperation::multiply:
		cout << "the multiply of :" << numbers.number1 << " & " << numbers.number2 << endl;
		break;
	case enOperation::devide:
		cout << "the devision of :" << numbers.number1 << " & " << numbers.number2 << endl;
		break;
	
	}
}

void generateThequestionAnswer(enOperation operation,
                               stNumbersInOP numbers,
                               int& correctCounter,
                               int& wrongCounter) {

	int answer = getAnswer();
	int correctAnswer;

	if(operation == enOperation::sum) {
		correctAnswer =addOp(numbers);
	} else if(operation == enOperation::sub) {
		correctAnswer = subtractOp(numbers);
	} else if(operation == enOperation::multiply) {
		correctAnswer = multiplyOp(numbers);
	} else {
		correctAnswer = devideOp(numbers);
	}

	cout << "the answer is :" << correctAnswer << endl;

	if(answer == correctAnswer) {
		cout << "you are correct \n";
		correctCounter++;
	} else {
		cout << "you are stupid with math \n";
		wrongCounter++;
	}


}

void playGame(int howManyQuestion,int& correctCounter,int& wrongCounter) {
	enLevel userLevel = readUserLevel();
	enOperation operation =readTheOperationTheUserWant();

	for(int i =1 ; i <= howManyQuestion ; i++) {
		stNumbersInOP numbers = generateTheNumber(userLevel);
		if(operation == enOperation::mixx){
		    enOperation randomizevalues = (enOperation)getRandomValue(1,4);
		    genrateQuestion(numbers,randomizevalues);
		    generateThequestionAnswer(randomizevalues,numbers,correctCounter,wrongCounter);
		}else{
		    genrateQuestion(numbers,operation);
		    generateThequestionAnswer(operation,numbers,correctCounter,wrongCounter);
		}
		
		

	}

	cout << "the final scoring msg is: " << endl;
	cout << "your correct answers are :" << correctCounter << endl;
	cout << "your wrong answers are :" << wrongCounter << endl;
	cout << " the overall score is :" << correctCounter << "/" << howManyQuestion <<endl;



}


int main()
{
	srand((unsigned)time(NULL));
	cout << "game have started\n";
	int correctCounter =0;
	int wrongCounter =0;
	int countQuestion = howManyQuestion();
	playGame(countQuestion,correctCounter,wrongCounter);

}

