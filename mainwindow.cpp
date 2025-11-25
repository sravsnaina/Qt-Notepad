#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"QFileDialog"
#include"QTextStream"
#include"QMessageBox"
#include"QFontDialog"
#include"QFont"
#include"QColorDialog"
#include"QColor"
#include"QPrinter"
#include"QPrintDialog"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setCentralWidget(ui->textEdit);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_actionNew_file_triggered()
{
    file_path="";
    ui->textEdit->setText("");
}


void MainWindow::on_actionOpen_File_triggered()
{
   QString File_name=QFileDialog::getOpenFileName(this,"open a file");
   file_path=File_name;
   QFile file(File_name);
   if(!file.open(QFile::ReadOnly | QFile::Text))
   {
       QMessageBox::warning(this,"..","file does not open");
       return;
   }

   QTextStream in(&file);
   QString text=in.readAll();
   ui->textEdit->setText(text);
   file.close();
}


void MainWindow::on_actionSave_triggered()
{
    QFile file(file_path);
    if(!file.open(QFile::WriteOnly | QFile::Text))
    {
        QMessageBox::warning(this,"..","file does not open");
        return;
    }

    QTextStream out(&file);
    QString text=ui->textEdit->toPlainText();
    out<<text;
    file.flush();
    file.close();
}


void MainWindow::on_actionSave_as_triggered()
{
    QString File_name=QFileDialog::getSaveFileName(this,"open a file");
    QFile file(File_name);
    if(!file.open(QFile::WriteOnly | QFile::Text))
    {
        QMessageBox::warning(this,"..","file does not open");
        return;
    }

    QTextStream out(&file);
    QString text=ui->textEdit->toPlainText();
    out<<text;
    file.flush();
    file.close();
}


void MainWindow::on_actionCut_triggered()
{
    ui->textEdit->cut();
}


void MainWindow::on_actionCopy_triggered()
{
    ui->textEdit->copy();
}


void MainWindow::on_actionPaste_triggered()
{
    ui->textEdit->paste();
}


void MainWindow::on_actionRedo_triggered()
{
    ui->textEdit->redo();
}


void MainWindow::on_actionUndo_triggered()
{
    ui->textEdit->undo();
}


void MainWindow::on_actionAbout_triggered()
{
    QString about_text="Author : Sravani\n";
    about_text +="Created : 25/11/2025\n";
    about_text+="Notepad";
    QMessageBox::about(this,"about notepad",about_text);

}


void MainWindow::on_actionFont_triggered()
{
    bool ok;
    QFont font=QFontDialog::getFont(&ok,this);
    if(ok)
    {
        QTextCharFormat format;
            format.setFont(font);

            QTextCursor cursor = ui->textEdit->textCursor();
            cursor.mergeCharFormat(format);
            ui->textEdit->mergeCurrentCharFormat(format);
    }
    else
     {
        return;
    }

}


void MainWindow::on_actionText_colour_triggered()
{
    QColor color=QColorDialog::getColor(Qt::white,this,"chose colour");
    if(color.isValid())
    {
        ui->textEdit->setTextColor(color);
    }
}


void MainWindow::on_actionText_background_colour_triggered()
{
    QColor color=QColorDialog::getColor(Qt::white,this,"chose colour");
    if(color.isValid())
    {
        ui->textEdit->setTextBackgroundColor(color);
    }
}


void MainWindow::on_actionEdit_background_colour_triggered()
{
    QColor color=QColorDialog::getColor(Qt::white,this,"choose colour");
      QPalette palette;
      palette.setColor(QPalette::Base,color);
      if(color.isValid())
          ui->textEdit->setPalette(palette);
}


void MainWindow::on_actionPrint_triggered()
{
   QPrinter print;
   print.setPrinterName("desired printer");
   QPrintDialog dialog(&print,this);
   if(dialog.exec()==QDialog::Rejected)
       return;

   ui->textEdit->print(&print);
}

