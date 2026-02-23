//Gilles Cadet (November 2009)

#include <QtCore/QCoreApplication>

#include <QFile>
#include <QStringList>
#include <QTime>

#define BLOCK_SIZE 4096

int compress(const QString &filename, QByteArray &ba)
{
	QFile file(filename);
	if (!file.open(QFile::ReadOnly)) {
		printf("Unable to open %s\n", filename.toAscii());
		return -1;
	}
	int file_size = 0;
	while (!file.atEnd()) {
		unsigned char buffer[BLOCK_SIZE];
		const int size = file.read((char *)buffer, BLOCK_SIZE);
		file_size += size;
		QByteArray buffer_compressed = qCompress(buffer, size, 9);
		Q_ASSERT_X(buffer_compressed.size() >= 0 && buffer_compressed.size() <= 0x7FFF, "uncompress", "bad size");
		ba.append(buffer_compressed.size() >> 8);
		ba.append(buffer_compressed.size() & 0xFF);
		ba.append(buffer_compressed);
#if 0
		QByteArray buffer_uncompressed = qUncompress(buffer_compressed);
		Q_ASSERT_X(buffer_uncompressed.size() == size, "uncompress", "bad compression/uncompression");
#endif
	}
	file.close();
	return file_size;
}

int uncompress(const QString &filename, const QByteArray &ba)
{
	//return 0;
	QFile file(filename);
	if (!file.open(QFile::WriteOnly)) {
		printf("Unable to open %s\n", filename.toUtf8().data());
		return -1;
	}	
	int file_size = 0;
	const unsigned char *data_last = (const unsigned char *)ba.data() + ba.size() - 2;
	int compressed_size;
	for (const unsigned char *data = (const unsigned char *)ba.data(); data < data_last; data += compressed_size + 2) {
		compressed_size = (data[0] << 8) + data[1];
		Q_ASSERT_X(compressed_size > 0 && compressed_size <= 0x7FFF, "uncompress", "bad size");
		QByteArray buffer_uncompressed = qUncompress(data+2, compressed_size);
		file.write(buffer_uncompressed);
		file_size += buffer_uncompressed.size();
	}
	file.close();
	return file_size;
}

int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);
	QString filename;
	QStringList args = a.arguments();
	if (args.size() == 2)
		filename = args.at(1);
	if (filename.isEmpty()) {
		printf("test_compress FILENAME\n");
		return 1;
	}
	QByteArray compressed_data;
	QTime chrono;
	chrono.start();
	printf("Compressing...\n");
	const int initial_file_size = compress(filename, compressed_data);
	if (initial_file_size < 0)
		return 1;
	const int ct = chrono.elapsed();
	printf("Uncompressing...\n");
	chrono.start();
	const int final_file_size = uncompress(filename + ".copy", compressed_data);
	if (final_file_size < 0)
		return 1;
	const int dt = chrono.elapsed();
	printf("Initial file size  : %d\n", initial_file_size);
	printf("Compressed size    : %d\n", compressed_data.size());
	printf("Ratio              : %.1f%%\n", compressed_data.size() * 100.0f / initial_file_size);	
	printf("Final file size    : %d\n", final_file_size);
	printf("Compressing time   : %d ms\n", ct);
	printf("Uncompressing time : %d ms\n", dt);
	return 0;
}
