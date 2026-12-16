#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <string>
#include <vector>

void executeCommand(const std::vector<std::string>& args, bool background);
void reapFinishedChildren();

#endif
