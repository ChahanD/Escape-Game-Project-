import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Joy
from std_msgs.msg import String, Empty,Header,Bool
from geometry_msgs.msg import Twist
from trajectory_msgs.msg import JointTrajectory
from trajectory_msgs.msg import JointTrajectoryPoint
import serial
import time

class ControlSecure(Node):

    def __init__(self):

        super().__init__('emagnet')
        self.detect = 0
        self.detect_prev = 0
        self.IsDetected=Bool()
        self.ser = serial.Serial(port='/dev/ttyUSB0',baudrate=9600)
        self.detect_metal_pub = self.create_publisher(Bool, 'detect_metal', 10)
        self.subscription = self.create_subscription(Bool,'grip',self.grip_callback,10)

    def grip_callback(self,msg):
        if(msg.data==1):
            byte =bytearray([1])
            self.ser.write(byte)
        elif(msg.data==0):
            byte =bytearray([0])
            self.ser.write(byte)

def main(args=None):
    rclpy.init(args=args)
    node = ControlSecure()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main()