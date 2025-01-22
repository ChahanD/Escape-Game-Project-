import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Joy
from std_msgs.msg import String, Empty,Header,Bool
from trajectory_msgs.msg import JointTrajectory
from trajectory_msgs.msg import JointTrajectoryPoint


class ControlSecure(Node):

    def __init__(self):

        super().__init__('joy_listener')

        self.publisher_control = self.create_publisher(JointTrajectory, 'scara_cpe_group_controller/joint_trajectory', 10)
        self.grip_pub = self.create_publisher(Bool, 'grip', 10)
        self.subscription = self.create_subscription(Joy,'joy',self.joy_callback,10)


        # Button mapping according to your provided mapping
        self.button_names = {0:"A", 1: "B",2: "X",3: "Y",4:"LB",5:"RB",6: "SELECT",7: "START",8: "XBOX",9:"L_STICK",10:"R_STICK"} #manette xbox 360
        self.axis_names = {0: "L_x", 1:"L_y", 3:"R_x", 4:"R_y", 6:"DPAD_y", 7:"DPAD_x"} #manette xbox 360
        self.button_is_pressed=False

        self.max_speed = 0.027 #a tester
        self.j1_angle = 0.0
        self.j2_angle = 0.0
        self.joint = JointTrajectory()
        self.msg_grip=Bool()

    def joy_callback(self, msg):
        buttons = msg.buttons
        axes = msg.axes

        # Check if any button is pressed
        for i, button in enumerate(buttons):
            if button == 1: # Button is pressed

                button_name = self.button_names.get(i, None)
                if button_name == "A":
                    self.msg_grip.data=True
                    self.get_logger().info(f'Aimant activé')
                    self.grip_pub.publish(self.msg_grip)
                if button_name == "B":
                    self.msg_grip.data=False
                    self.get_logger().info(f'Aimant désactivé')
                    self.grip_pub.publish(self.msg_grip)


        for i, axis in enumerate(axes):
            msg = String()

            axis_name = self.axis_names.get(i, None)
            
            if ((axis_name == "L_x") and (abs(axis) > 0.01)): 
                speed_x = self.max_speed * axis
                self.j1_angle=self.j1_angle+speed_x
                if self.j1_angle<-1.7:
                    self.j1_angle=-1.7
                if self.j1_angle>1.7:
                    self.j1_angle=1.7    
                self.get_logger().info(f'deplacement gauche droite')
            if ((axis_name == "L_y") and (abs(axis) > 0.01)):
                self.get_logger().info(f'deplacement avant arriere')
            if ((axis_name == "R_x") and (abs(axis) > 0.01)):
                speed_x = self.max_speed * axis
                self.j2_angle=self.j2_angle+speed_x
                if self.j2_angle<-2.7:
                    self.j2_angle=-2.7
                if self.j2_angle>2.7:
                    self.j2_angle=2.7   
                self.get_logger().info(f'rotation')
            if ((axis_name == "R_y") and (abs(axis) > 0.01)):
                self.get_logger().info(f'deplacement haut bas')

        msg = JointTrajectory()
        msg1 = JointTrajectoryPoint()
        msg2 = Header()
        msg2.frame_id = 'base_link'
        msg.joint_names = ['shoulder_1_joint','shoulder_2_joint']
        msg1.positions = [self.j1_angle, self.j2_angle]
        msg.points.append(msg1)
        self.publisher_control.publish(msg)


def main(args=None):
    rclpy.init(args=args)
    node = ControlSecure()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main()