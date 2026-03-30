#include "kernel.h"

extern int userMain(int argc, char** argv);

void IdleThread::run(){
	while (1);
}

IdleThread::IdleThread() : Thread(0, 0, 0) {
	alloc(myPCB, PCB());
	myPCB->timeSlice = 1;
	myPCB->status = idle;
	myPCB->init(minStackSize);
	myPCB->myThread = this;
	PCB::Idle = this->myPCB;
}

void MainThread(){
	alloc(PCB::Main, PCB());
	PCB::Main->timeSlice = 1;
	PCB::Main->status = runnable;
	PCB::running = PCB::Main;
}

void UserMainThread::run() {
	ret = userMain(argC, argV);
}

UserMainThread::UserMainThread(int argC, char* argV[]) : Thread(0, 0, 0) {
	alloc(myPCB, PCB());
	myPCB->status = notStarted;
	myPCB->Id = PCBKernelList->pushBack(myPCB);
	myPCB->init(maxStackSize);
	myPCB->myThread = this;
	this->argC = argC;
	this->argV = argV;
	ret = 0;
	PCB::UserMain = myPCB;
}

/*

IdleThread::IdleThread() : Thread(0, 0, 0) {
	alloc(myPCB, PCB());
	if (!myPCB || !myPCB->createdSuccessfully) {
		print("Memory allocation error occured while constructing IdleThread. \n");
		PCB::Idle = 0;
		return;
	}
	myPCB->timeSlice = 1;
	myPCB->status = idle;
	myPCB->init(minStackSize);
	if (!myPCB->createdSuccessfully) {
		dealloc(myPCB);
		PCB::Idle = 0;
		return;
	}
	myPCB->myThread = this;
	PCB::Idle = this->myPCB;
}

void MainThread(){
	alloc(PCB::Main, PCB());
	if (!PCB::Main || !PCB::Main->createdSuccessfully) {
		print("Memory allocation error occured while constructing MainThread. \n");
		return;
	}
	PCB::Main->timeSlice = 1;
	PCB::Main->status = runnable;

	PCB::running = PCB::Main;
}

void UserMainThread::run() {
	ret = userMain(argC, argV);
}

UserMainThread::UserMainThread(int argC, char* argV[]) : Thread(0, 0, 0) {
	alloc(myPCB, PCB());
	if (!myPCB ) {
		print("Memory allocation error occured while constructing UserMainThread. \n");
		return;
	}
	myPCB->status = notStarted;
	myPCB->Id = PCBKernelList->pushBack(myPCB);
	if (myPCB->Id == -1) {
		print("Memory allocation error occured while adding UserMainThread to the global list. \n");
		dealloc(myPCB);
		return;
	}
	myPCB->init(maxStackSize);
	if (!myPCB || !myPCB->createdSuccessfully) {
		PCBKernelList->remove(myPCB);
		dealloc(myPCB);
		return;
	}
	myPCB->myThread = this;
	this->argC = argC;
	this->argV = argV;
	ret = 0;
	PCB::UserMain = myPCB;
}*/
