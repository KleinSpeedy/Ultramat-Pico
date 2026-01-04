#!/usr/bin/env python3

import commands_pb2
import serial
import time


def AssignPayload(msg):
    # HELLO_THERE = 1;
    if msg.type == 1:
        return
    # STOP = 2;
    if msg.type == 2:
        msg.stop.takeDefaultPos = bool(input("Input Stop: "))
    # RECIPE_STEP = 3;
    if msg.type == 3:
        msg.step.xPos = int(input("Input x: "))
        msg.step.yCount = int((input("Input y: ")))
    # MOVE_X = 4;
    if msg.type == 4:
        msg.xPos = int(input("Input x pos: "))
    # MOVE_Y = 5;
    if msg.type == 5:
        msg.yCount = int(input("Input y count: "))


def PromptForMsg(msg):
    msg.id = int(input("Input Message ID: "))
    print("(1) Hello There (2) Stop (3) Step (4) X (5) Y")
    msg.type = int(input("Input Message Type: "))
    AssignPayload(msg)
    print(msg)


def main():
    port = input("Input serial port (/dev/ttyACM0): ").strip() or '/dev/ttyACM0'
    while True:
        msg = commands_pb2.Message()
        PromptForMsg(msg)
        with serial.Serial(port, 115200, timeout=1) as s:
            out = msg.SerializeToString()
            s.write(out)
            resp = commands_pb2.Response()
            resp.ParseFromString(s.readline())
            print(resp)

if __name__ == "__main__":
    main()
