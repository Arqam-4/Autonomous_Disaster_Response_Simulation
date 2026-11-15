#include "Logger.h"

Logger::Logger() {
    fileOpen = false;
    showOnScreen = false;
}

Logger::~Logger() {
    close();
}

bool Logger::open(string path) {
    file.open(path);

    if (!file.is_open()) {
        fileOpen = false;
        return false;
    }

    fileOpen = true;
    file << "step,category,id,detail" << endl;
    return true;
}

void Logger::close() {
    if (fileOpen) {
        file.close();
        fileOpen = false;
    }
}

bool Logger::isOpen() const {
    return fileOpen;
}

void Logger::setShowOnScreen(bool show) {
    showOnScreen = show;
}

// One line per record: step,category,id,detail
// Commas inside the detail are replaced so the file stays a clean CSV
void Logger::log(int step, string category, int id, string text) {
    for (int i = 0; i < (int)text.size(); i++) {
        if (text[i] == ',') {
            text[i] = ';';
        }
    }

    if (fileOpen) {
        file << step << "," << category << "," << id << "," << text << "\n";
    }

    if (showOnScreen) {
        cout << "[step " << step << "] " << category;
        if (id > 0) {
            cout << " " << id;
        }
        cout << ": " << text << endl;
    }
}

ofstream& Logger::getFile() {
    return file;
}
