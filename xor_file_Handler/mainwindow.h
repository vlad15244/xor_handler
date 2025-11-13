#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>
#include <QTimer>
#include <QThread>
#include <QProgressDialog>
#include <QQueue>
#include <QFileInfo>
#include <QDebug>
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QFile>



class Buffer{

    public:
        explicit Buffer(const QString& fileName) {
            _buffer.setFileName(fileName);
        }
        QFile _buffer;

    public:
        //Сеттер для директории  полученных файлов
        void setName(const QString& name);
        bool isRead_Only();
        bool isWrite_Only();


};

class Files
{
    public:
        Files();

    private:
        QString _name;

    public:
        //Сеттер для директории  полученных файлов
        void setName(const QString& name) { _name = name; }
        QString getName() {return _name;};

};

class FileHandler: public QObject{

        Q_OBJECT

    public:
        //Конструктор с явным указанием типа
        explicit FileHandler(QObject *parent = nullptr);
        //Сеттер для директории исходных файлов
        void setInputDirectoryWithMask(const QString &directory_mask) { _inputMask = directory_mask; }
        //Сеттер для директории  полученных файлов
        void setOutputDirectory(const QString &path) { _outputDir = path; }
        //Сеттер для указателя "перезапись существующих файлов"
        void setOverwrite(bool is_overwrite) { _is_overwrite = is_overwrite; }
        //Сеттер для битовой маски - ключа
        void setXorKeyValue(const QByteArray &xorkey) { _xorKey = xorkey; }
        //Метод - добавлем "файлы для обработки"
        void addFileToProcess(const QString &filePath);


    public:
        void ClearFile();

    public slots:
        void RunAllFiles();

    signals:
        void Done(const QString &input, const QString &output, qint64 size);
        void progress(int current, int total);
        void finished();
        void error(const QString &msg);

    private:
        //Вутренние поля
        int _processedFiles;
        int _totalBytes;
        //--Поля. которые получим с экрана
        QString _inputMask;
        QString _outputDir;
        bool _is_overwrite;
        QByteArray _xorKey;
        QQueue<Files> _filesToRun; //Массив всех файлов - храним имена


        QString generateOutputPath(const QString &inputPath);
        //Обработка одного файла
        bool RunOneFiles(const QString &inputPath, QString &outputPath);

};

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onBrowseInputMask();
    void onBrowseOutputDirectory();
    void onStartProcessing();
    void onTimerTick();
    void onFileProcessed(const QString &input, const QString &output, qint64 size);
    void onProgressBar(int current, int total);
    void onProcessingFinished();
    void onProcessingError(const QString &msg);
    void setupConnections();
    void onCheckBoxState(int state);

    void on_btnBrowseMask_clicked();

private:
    Ui::MainWindow *ui;
    QTimer *_timer;
    QThread *_workerThread;
    FileHandler *_handler;
    QProgressDialog *_progressDialog;
    QMessageBox *_message;

    int m_processedFiles;
    qint64 m_totalBytes;
    QString OutputPath(const QString &inputPath);
    void infoMessage(const QString &input, int type);

};
#endif // MAINWINDOW_H
