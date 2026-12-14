#include "DaemonApplicationInfo.h"

#include "FileUtils.h"

#include <iostream>

namespace Threader::Utils
{

DaemonApplicationInfo::DaemonApplicationInfo()
    : _arguments({})
    , _binaryFileName(std::string())
    , _binaryPath(std::string())
{
}

void DaemonApplicationInfo::setArguments(int argc, char *argv[])
{
    auto originalBinaryFileName = FileUtils::linkTarget(std::string("/usr/local/bin/") + argv[0]);

    for (int i = 0; i < argc; i++)
    {
        if (0 == i && originalBinaryFileName.length() > 0)
            _arguments.push_back(originalBinaryFileName);
        else
            _arguments.push_back(argv[i]);
    }
    _commandLine.setArguments(_arguments);

    _binaryFileName = FileUtils::extractFileName(_commandLine.binaryFileName());
    _binaryPath = FileUtils::extractFilePath(FileUtils::absolutePath(_commandLine.binaryFileName()));
}

CommandLineParser &DaemonApplicationInfo::commandLine()
{
    return _commandLine;
}

const std::string &DaemonApplicationInfo::binaryFileName() const
{
    return _binaryFileName;
}

const std::string &DaemonApplicationInfo::binaryPath() const
{
    return _binaryPath;
}

}
