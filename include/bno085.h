#ifndef BNO085_H
#define BNO085_H

extern float yaw;

void initBNO085();
void updateBNO085();
float obtenerYaw();
void printBNO085Data();

#endif
