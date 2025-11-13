#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QIntValidator>

Files::Files()
{

}

void Buffer::setName(const QString &name){
    _buffer.setFileName(name);
}

bool Buffer::isRead_Only(){
        /*проверяем что файл открыт только на чтение*/
    if (_buffer.open(QIODevice::ReadOnly)) {
        return true;
    }
}

bool Buffer::isWrite_Only(){
        /*проверяем что файл открыт только на запись или очистку перед чтением*/
    if (_buffer.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return true;
    }

}

FileHandler::FileHandler(QObject *parent)
    : QObject(parent), _is_overwrite(false) {}

void FileHandler::addFileToProcess(const QString &filePath) {
    /*добавим в массив файлов новый элемент*/
    Files file;
    file.setName(filePath);
    _filesToRun.enqueue(file);
}

QString FileHandler::generateOutputPath(const QString &inputPath) {
    /*получим инфомармацию и файлах*/
    QFileInfo info(inputPath);
    QString fileName = info.fileName();
    return _outputDir + "/" + fileName;
}


void FileHandler::ClearFile()
{
    _filesToRun.clear();
}

void FileHandler::RunAllFiles() {
    /*очишаем все счетчики перед процессом
    далее идем циклом по всем файлам в _filesToRun
    */

    _processedFiles = 0;
    _totalBytes = 0;

    for (Files file_var:_filesToRun)
    {
        QString inputPath = file_var.getName();
        QString outputPath = generateOutputPath(inputPath);
        if (RunOneFiles(inputPath, outputPath)) {
            _processedFiles++;
            emit Done(inputPath, outputPath, QFileInfo(inputPath).size());
            emit progress(_processedFiles, _filesToRun.size() + _processedFiles);
        } else {
            emit error("Ошибка обработки файла: " + inputPath);
        }

    }
    emit finished();

}

bool FileHandler::RunOneFiles(const QString &inputPath, QString &outputPath) {
    Buffer buffer_input(inputPath);
    if (!buffer_input.isRead_Only()){
        qDebug() << "Не удалось открыть файл для чтения:" << inputPath;
        return false;
    }

    Buffer buffer_output(outputPath);
    //Проверяем, что в выходной директории файла нет
    if (!buffer_output._buffer.exists() && !_is_overwrite) {

        int counter = 1;
        QFileInfo info(outputPath);
        QString base = info.path() + "/" + info.completeBaseName();
        QString ext = info.suffix();

        do {
            outputPath = QString("%1_%2.%3").arg(base).arg(counter).arg(ext);
            counter++;
        } while (QFile::exists(outputPath));
    }

    if (!buffer_output.isWrite_Only()) {
        qDebug() << "Не удалось открыть файл для записи:" << outputPath;
        buffer_output._buffer.close();
        return false;
    }

    if (_xorKey.size() == 0)
    {
        qDebug() << "Ключ преобразования пустой";
        return false;
    }

    //Переменные для буфера
    const int bufferSize = 8192;
    char buffer[bufferSize];
    qint64 bytesRead;
    //Идем фиклом строкам
    while ((bytesRead = buffer_input._buffer.read(buffer, bufferSize)) > 0) {
        for (qint64 i = 0; i < bytesRead; ++i) {
            buffer[i] ^= _xorKey[i % _xorKey.size()]; //Делаем XOR
        }
        buffer_output._buffer.write(buffer, bytesRead); //Запишем полученное значение в файлы оутпут директории
    }

    buffer_input._buffer.close();
    buffer_output._buffer.close();
    return true;
}


MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent)
        , ui(new Ui::MainWindow)
    {
        /**/
        ui->setupUi(this);
        /*привязка к элементам визуализации*/
        setupConnections();
        /*запуск таймера*/
        _timer = new QTimer(this);
        connect(_timer, &QTimer::timeout, this, &MainWindow::onTimerTick);

        _workerThread = new QThread;
        _handler = new FileHandler;
        _handler->moveToThread(_workerThread);

        connect(_handler, &FileHandler::Done,
                this, &MainWindow::onFileProcessed);
        connect(_handler, &FileHandler::progress,
                this, &MainWindow::onProgressBar);
        connect(_handler, &FileHandler::finished,
                this, &MainWindow::onProcessingFinished);
        connect(_handler, &FileHandler::error,
                this, &MainWindow::onProcessingError);

        _workerThread->start();

    }

MainWindow::~MainWindow() {
    _workerThread->quit();
    _workerThread->wait();
    delete ui;
}

void MainWindow::setupConnections() {
    // ограничение только цифры
    ui->lineEditInterval->setValidator(new QIntValidator(this));

    /*
     * привязка кнопок и чек боксов к методам класса MainWindow
     */

    connect(ui->btnBrowseMask, &QPushButton::clicked,
            this, &MainWindow::onBrowseInputMask);
    connect(ui->btnBrowseOutput, &QPushButton::clicked,
            this, &MainWindow::onBrowseOutputDirectory);
    connect(ui->btnStart, &QPushButton::clicked,
            this, &MainWindow::onStartProcessing);
    connect(ui->checkBoxTimer, &QCheckBox::stateChanged,
            this, &MainWindow::onCheckBoxState);

}

void MainWindow::onBrowseInputMask() {
    QString mask = QFileDialog::getOpenFileName(
        this, "Выберите маску файлов", "", "Все файлы (*)");
    if (!mask.isEmpty())
        ui->lineEditMask->setText(mask);
}

void MainWindow::onBrowseOutputDirectory() {
    QString dir = QFileDialog::getExistingDirectory
        (this, "Выберите выходную директорию");
    if (!dir.isEmpty())
        ui->lineEditOutputDir->setText(dir);
}

void MainWindow::infoMessage(const QString &input, int type)
{

    switch (type){
    case 1:
        QMessageBox::warning(this, "Ошибка", input);
        break;
    case 2:
        QMessageBox::information(this, "Нет файлов",input);
        break;
    case 3:
        QMessageBox::information(this, "Готово",input);
        break;
    case 4:
        QMessageBox::warning(this, "Нет файлов", input);
        break;
    }

}

void MainWindow::onCheckBoxState(int state)
{
    if (state == Qt::Checked){

        if (ui->lineEditInterval->text().isEmpty())
        {
            infoMessage("Пустая строка", 1);
            return;
        }

        if (ui->lineEditInterval->text().toInt() == 0)
        {
            infoMessage("Не указан интервал", 1);
            return;
        }

        _timer->start(ui->lineEditInterval->text().toInt() * 1000); //умн. на 1000 так как в секундах
    }
    else
    {
        _timer->stop();
    }
}

void MainWindow::onStartProcessing() {

    //Проверяем входную директорию
    if (ui->lineEditMask->text().isEmpty()) {
        infoMessage("Укажите маску файлов!", 1);
        return;
    }
    //Проверяем выходную директорию
    if (ui->lineEditOutputDir->text().isEmpty()) {
        infoMessage("Укажите выходную директорию!", 1);
        return;
    }

    // Проверяем битовый ключ н
    QString xorStr = ui->lineEditXor->text();
    if (xorStr.length() != 16) {
            infoMessage("Значение ключа должно быть 16 символов!", 1);
        return;
    }

    QByteArray xorValue;
    //идем циклом по всему значению и формируем из пар десятичное число
    for (int index = 0; index < xorStr.length(); index += 2) {
        bool is_ok;
        QString byteStr = xorStr.mid(index, 2);
        char byte = byteStr.toInt(&is_ok, 16);
        if (!is_ok) {
            infoMessage("Ошибка преобразования" + byteStr, 1); //add
            return;
        }
        xorValue.append(byte);
    }
    //Говорим обработчику чфайлов ключ
    _handler->setXorKeyValue(xorValue);

    // Собираем список файлов по маске
    QDir _inputDir(QFileInfo(ui->lineEditMask->text()).path());
    QString _fileName = QFileInfo(ui->lineEditMask->text()).fileName();
    QFileInfoList _files = _inputDir.entryInfoList(
        QStringList() << _fileName,
        QDir::Files | QDir::Readable,
        QDir::Name);

    if (_files.isEmpty()) {
            infoMessage("Отсуствуют файлы", 4);
        return;
    }

    _handler->setOutputDirectory(ui->lineEditOutputDir->text());
    _handler->setOverwrite(ui->checkBoxOverwrite->isChecked());
    //Добавим обработчику все файлы - указанные в инпут директории
    for (QFileInfo &fileInfo: _files) {
        _handler->addFileToProcess(fileInfo.absoluteFilePath());
    }

    // Настройка прогресса
    m_processedFiles = 0;
    m_totalBytes = 0;
    //находим скольо байтов надо обработать
    for ( QFileInfo &fileInfo: _files) {
        m_totalBytes += fileInfo.size();
    }

    if (m_totalBytes > 0) {
        _progressDialog = new QProgressDialog("Обработка файлов...", "Отмена", 0, 100, this);
        _progressDialog->setWindowModality(Qt::WindowModal);
        _progressDialog->setAutoReset(false);
        _progressDialog->hide();

        _progressDialog->setLabelText("Обработка файлов...");
        _progressDialog->setRange(0, _files.size());
        _progressDialog->setValue(0);
        _progressDialog->show();

        _progressDialog->raise();
        _progressDialog->activateWindow();
    }
    //Вызываем метод обработки
    QMetaObject::invokeMethod(_handler, &FileHandler::RunAllFiles);
}

void MainWindow::onTimerTick() {
    onStartProcessing();  //
}


void MainWindow::onFileProcessed(const QString &input, const QString &output, qint64 size) {
    ui->listWidgetLogs->addItem(QString("Обработан: %1 → %2 (%3 байт)")
                                    .arg(input).arg(output).arg(size));
}

void MainWindow::onProgressBar(int current, int total) {
    _progressDialog->setValue(current);
    _progressDialog->setLabelText(QString("Обработано файлов: %1 из %2")
                                       .arg(current).arg(total));
}

void MainWindow::onProcessingFinished() {
    _progressDialog->hide();
    _handler->ClearFile();
    infoMessage("Обработка завершена", 3);
}

void MainWindow::onProcessingError(const QString &msg) {
    _progressDialog->hide();
    QMessageBox::critical(this, "Ошибка", msg);
}

QString MainWindow::OutputPath(const QString &inputPath) {
    QFileInfo info(inputPath);
    QString fileName = info.fileName();
    return ui->lineEditOutputDir->text() + "/" + fileName;
}
