#include "main.h"

#include <QtCore/QCoreApplication>

#include <QBuffer>
#include <QDataStream>
#include <QMetaMethod>

template <typename A, typename B = void>
class ParamCount
{
public:
	static const int PARAM_COUNT = 2;
};

template <typename A>
class ParamCount<A>
{
public:
	static const int PARAM_COUNT = 1;
};

template <typename A, int B>
class TC
{
public:
	int show(bool a)
	{
		printf("Visible: %d\n", a);
		return !a;
	}
	void show1()
	{
		if (B == 1) printf("1\n");
		if (B == 2) printf("2\n");
		if (B == 3) printf("3\n");
	}
	void show2()
	{
		if (B == 1) printf("1\n");
		if (B == 2) printf("2\n");
		if (B == 3) printf("3\n");
	}
	void show3()
	{
		if (B == 1) printf("1\n");
		if (B == 2) printf("2\n");
		if (B == 3) printf("3\n");
	}
};

template <typename A, typename B>
void print_param_count(A test, B test2)
{
	ParamCount<A, B> pc;
	printf("Param count: %d\n", pc.PARAM_COUNT);
}

template <class CLASS, typename T1>
void remote_call(const QString &method_name, int (CLASS::*method) (T1 p1), T1 a1)
{
	printf("%X\n", method);
}

template <class CLASS, typename T1>
class RemoteMethod
{
	
	typedef int (CLASS::*REMOTE_METHOD) (T1);

public:
	RemoteMethod(const QString &name, REMOTE_METHOD method) {}
	~RemoteMethod() {}

private:
	QString _name;
	//int (CLASS::*
};

void test(int a)
{
	
}

char *ba2str(const QByteArray &ba)
{
	char *s = new char[ba.size()+1], *ps = s;
	for (int i = 0; i < ba.size(); i++, ps++)
		*ps = ba[i];
	*ps = 0;
	return s;
}

int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);
	ParamCount<int, float> pc;
	TC<int, pc.PARAM_COUNT> tc;
	tc.show1();
	print_param_count(5, 5);
	test(6);
	
	QBuffer buf;
	buf.open(QIODevice::WriteOnly);
	QDataStream ds(&buf);
	ds << 5;
	ds << 3.5f;
	ds << QString("ta mère en short");

	size_t i = 0;

	QByteArray ba = buf.data();
	
	for (int i = 0; i < ba.size(); i++)
		printf("Byte #%02d = %03d (c = '%c')\n", i, (char)ba[i], (char)ba[i] >= 32 ? (char)ba[i] : ' ');

	QBuffer buf2(&ba);
	buf2.open(QIODevice::ReadOnly);
	QDataStream ds2(&buf2);
	int n = -1;
	float n2 = -1.0f;
	int string_len = 0;
	QString s;
	ds2 >> n;
	ds2 >> n2;	
	//ds2 >> string_len;
	//ds2 >> s;	
	printf("n: %d\n", n);
	printf("n2: %f\n", n2);
	//printf("len: %d\n", string_len);
	printf("len_s: %d\n", strlen(s.toAscii()));
	char str[256];
	strcpy(str, s.toAscii());
	printf("s: %s\n", str);

	const QByteArray &ba2 = buf2.data();
	for (int i = buf2.pos(); i < ba2.size(); i++)
		printf("Byte #%02d = %03d (c = '%c')\n", i, (char)ba2[i], (char)ba2[i] >= 32 ? (char)ba2[i] : ' ');

	
	printf("TC::show1 %08X\n", &TC<float, 1>::show1);
	printf("TC::show1 %08X\n", &TC<int, 1>::show1);
	printf("TC::show1 %08X\n", &TC<float, 1>::show1);

	printf("TC::show2 %08X\n", &TC<float, 1>::show2);
	printf("TC::show2 %08X\n", &TC<int, 1>::show2);
	printf("TC::show2 %08X\n", &TC<float, 1>::show2);
	
	printf("TC::show3 %08X\n", &TC<float, 1>::show3);
	printf("TC::show3 %08X\n", &TC<int, 1>::show3);
	printf("TC::show3 %08X\n", &TC<float, 1>::show3);

	int (TC<int, 1>::*M_SHOW) (bool p1) = &TC<int, 1>::show;

	remote_call("show", M_SHOW, true);

	MaClass *mc = new MaClassNext;

	const QMetaObject &mo = *mc->metaObject();

	QString ms;

	ms.sprintf("test %d", 3);

	//wprintf("Q_STRING: %s\n", ms.toStdWString());

	for (int a = 0; a < mo.methodCount(); a++) {
		QMetaMethod m = mo.method(a);
		printf("Method #%d:\n", a+1);
		printf(" - access: %d\n", m.access());
		printf(" - type: %s\n", m.typeName());
		printf(" - signature: %s\n", m.signature());
		printf(" - tag: %s\n", m.tag());
		printf(" - parameters: \n");
		printf("   - types: ");
		for (int b = 0; b < m.parameterTypes().count(); b++) {
			if (b) printf(", ");
			printf("%s", ba2str(m.parameterTypes().at(b)));
		}
		printf("\n");
		printf("   - params: ");
		for (int b = 0; b < m.parameterNames().count(); b++) {
			if (b) printf(", ");
			printf("%s", ba2str(m.parameterNames().at(b)));
		}
		printf("\n");
	}
	
	return a.exec();
}
