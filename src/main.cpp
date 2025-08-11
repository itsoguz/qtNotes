#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QTextEdit>
#include <QListWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFile>
#include <QDataStream>

QMainWindow* mainWindow;
QListWidget* notesList;
QTextEdit* notesEditor;
QPushButton* saveButton;        // to save the note in notesEditor to notesList
QPushButton* deleteButton;      // For deleting a note from notesList
QPushButton* newButton;         //
QMap<QString, QString> notes;

void setupUI();
void saveCurrentNote();         // save to QMap container and populate the notesList widget
void deleteSelectedNote();
void selectNote(QListWidgetItem* item);
void loadNotes();
void saveNotes();               // save to QFile
void updateNotesList();

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    setupUI();
    loadNotes();
    mainWindow->show();

    return app.exec();
}

void setupUI() {
    mainWindow = new QMainWindow;
    mainWindow->setWindowTitle("qtNotes");
    mainWindow->resize(1280, 720);

    QWidget* centralWidget = new QWidget;
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);

    // Left Panel - Saved Notes List
    QWidget* leftPanel = new QWidget;
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    notesList = new QListWidget;
    leftLayout->addWidget(notesList);

    deleteButton = new QPushButton("Delete Note");
    leftLayout->addWidget(deleteButton);
    QObject::connect(deleteButton, &QPushButton::clicked, deleteSelectedNote);
    mainLayout->addWidget(leftPanel, 1);

    newButton = new QPushButton("New Note");
    leftLayout->addWidget(newButton);
    QObject::connect(newButton, &QPushButton::clicked, []() {
        notesEditor->clear();
        notesList->clearSelection();
    });

    QObject::connect(notesList, &QListWidget::itemClicked, selectNote);

    // Right Panel - Notes Editor
    QWidget* rightPanel = new QWidget;
    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);
    notesEditor = new QTextEdit;
    notesEditor->setPlaceholderText("Write your notes here...");
    rightLayout->addWidget(notesEditor, 2);

    saveButton = new QPushButton("Save Note");
    rightLayout->addWidget(saveButton);
    mainLayout->addWidget(rightPanel, 2);

    QObject::connect(saveButton, &QPushButton::clicked, saveCurrentNote);

    QObject::connect(mainWindow, &QMainWindow::destroyed, saveNotes);

    mainWindow->setCentralWidget(centralWidget);

}

void saveCurrentNote() {
    QString noteTitle = notesEditor->toPlainText().left(40).trimmed();
    if (noteTitle.isEmpty()) {
        QMessageBox::warning(mainWindow, "Error!", "Note cannot be empty.");
        return;
    }

    notes[noteTitle] = notesEditor->toPlainText();
    saveNotes();
    updateNotesList();
    notesEditor->clear();

}

void deleteSelectedNote() {
    QListWidgetItem* selectedItem = notesList->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(mainWindow, "Error!", "No note selected.");
        return;
    }

    QString title = selectedItem->text();
    notes.remove(title);
    delete notesList->takeItem(notesList->row(selectedItem));

    saveNotes();
    updateNotesList();
    notesEditor->clear();

}

void selectNote(QListWidgetItem* item) {
    QString title = item->text();
    notesEditor->setText(notes[title]);

}

void loadNotes() {
    QFile file("notes.dat");
    if (file.open(QIODevice::ReadOnly)) {
        QDataStream in(&file);
        in >> notes;
        file.close();
    }
    updateNotesList();
}

void saveNotes() {
    QFile file("notes.dat");
    if (file.open(QIODevice::WriteOnly)) {
        QDataStream out(&file);
        out << notes;
        file.close();
    }

}

void updateNotesList() {
    notesList->clear();
    for (const QString& title : notes.keys()) {
        notesList->addItem(title);
    }
}
