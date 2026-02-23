#include "main.h"

int main(int argc, char *argv[])
{
	Application a(argc, argv);

	//a.setStyle("cde");
	//a.setStyle("plastic");

	a.initialise();
	return a.exec();
}