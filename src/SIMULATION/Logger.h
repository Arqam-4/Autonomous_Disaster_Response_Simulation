#ifndef LOGGER_H
#define LOGGER_H

#include <fstream>
#include <iostream>
#include <string>
using namespace std;

class Logger {
private:
    ofstream file;
    bool fileOpen;
    bool showOnScreen;

public:
    Logger();
    ~Logger();

    bool open(string path);
    void close();
    bool isOpen() const;
    void setShowOnScreen(bool show);

    void log(int step, string category, int id, string text);
    ofstream& getFile();
};

#endif
