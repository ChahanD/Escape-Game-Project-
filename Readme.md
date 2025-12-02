# Escape Game -   Project

## Introduction

In this project, we designed and built an escape game that integrates challenges based on robotics and interactive electronics. The objective was to create an engaging and immersive experience [...] 

To reach this goal, we used a wide range of hardware, including the humanoid robot Pepper, various sensors (weight, infrared, etc.), actuators, electronic boards [...] 

On the software side, we used advanced technologies such as MQTT for network communication, image processing using Python and OpenCV for vision challenges, and [...] 

Available resources for this project:
 - [Escape game pitch video](https://youtu.be/09Q3UKofZAY)
 - [Escape game installation video](https://youtu.be/sv5BqVjxGpg)
 - [Project presentation](https://gitlab.com/cpelyon/rob/5eti-2024-2025/projet/Sujet_1_EscapeGame/S1_G1_Linnel_Castanier_Esmilaire_Donikian_Reche_Ludwig/-/blob/main/Escape_Game.pdf)


## Table of contents

- [Introduction](#introduction)
- [Table of contents](#table-of-contents)
- [Challenges](#challenges)
  - [LED game](#led-game)
  - [Colored cables](#colored-cables)
  - [Weight sensor](#weight-sensor)
  - [SCARA arm](#scara-arm)
  - [Maze](#maze)
  - [Propeller](#propeller)
  - [Wire loop](#wire-loop)
  - [Vision](#vision)
  - [Symbol screens](#symbol-screens)
  - [Chest](#chest)
- [Interface](#interface)
  - [MQTT server](#mqtt-server)
- [Universe](#universe)
  - [Theme: "The Laboratory of the Future: Reactivate Nova"](#theme-the-laboratory-of-the-future-reactivate-nova)
  - [Context](#context)
  - [Challenge 1: "LED Game"](#challenge-1-led-game)
  - [Challenge 2: "Colored Cables"](#challenge-2-colored-cables)
  - [Challenge 3: "Weight Sensor"](#challenge-3-weight-sensor)
  - [Challenge 4: "Maze"](#challenge-4-maze)
  - [Challenge 5: "Pepper"](#challenge-5-pepper)
  - [Challenge 6: "Propeller"](#challenge-6-propeller)
  - [Challenge 7: "Wire Loop"](#challenge-7-wire-loop)
  - [Challenge 8: "Vision"](#challenge-8-vision)
  - [Challenge 9: "Symbol Screen"](#challenge-9-symbol-screen)
  - [Challenge 10: "Chest"](#challenge-10-chest)
  - [Solutions](#solutions)
- [Conclusion](#conclusion)

## Challenges

Below you will find the order of the challenges:

<img src="data_readme/epreuves.png" width="600">

### LED game

Input: This challenge does not require clues or special materials \
Output: The interface displays instructions for the colored cables challenge

Materials:
 - 4 colored LEDs
 - 4 buttons
 - An ESP32 Beetle-C6
 - A 3D-printed enclosure
 - Appropriate resistors for each LED color, around 200 Ω (minimal)

Photos:

<img src="data_readme/LED.jpg" width="300">
<img src="data_readme/algo_LED.png" width="300">



### Colored cables

Input: You need the clue sheet shown on the interface \
Output: The screen on the enclosure displays the target weight for the weight sensor challenge

Materials:
 - 10 cables (different colors) and 10 pull-up resistors
 - An ESP32 TTGO display
 - A 3D-printed enclosure

Photos:

<img src="data_readme/cables.jpg" width="300">

Flowchart:

Here is the flowchart for the colored cables challenge:

![Colored cables](data_readme/algo_cables.png)



### Weight sensor

Input: The target weight shown on the interface \
Output: (see linked flowchart / further steps)

Materials:
 - Weight sensor (reference to be added)
 - SCARA arm ??

Photos:

Flowchart:

Here is the flowchart for the weight sensor challenge:

![Weight sensor](data_readme/algo_poids.png)



### SCARA arm

Input: This challenge requires knowing the target weight.
Output: You obtain clues for the vision challenge.

Materials:
 - A SCARA arm made of 2 Dynamixel motors, an electromagnet, and an Arduino Nano
 - A gamepad
 - 1, 2, and 5 cent coins to reach the correct weight
 - A box with a plexiglass top (not built)
 - USB adapter for Dynamixels, micro USB cable for the Arduino, and a 12V power supply

Photos:

Launch

There are two launch files in the scara workspace. Launch order matters!

ros2 launch scara_joy scara1.launch.py

Make sure the gamepad is working; moving the joysticks should produce messages indicating operation.
If there is a USB port issue, change line 19 in emagnet.py to set the correct port.

Then launch:

ros2 launch scara_cpe_description scara.launch.py

The arm should move to position 0,0 and then be controllable with the gamepad.



### Maze

Input: This challenge does not require clues or special materials \
Output: You retrieve a propeller for the propeller challenge and obtain a list of words for the Pepper challenge

Materials:
 - POLOLU-1134 infrared sensor to detect the propeller exit
 - ESP32 Beetle-C6 to manage the sensor
 - Plexiglass sheet
 - Thin wooden board
 - A 3D-printed piece to hide the exit sensor and secure the ESP32 and sensor
 - Wooden supports to hold the maze vertically
 - 3D-printed walls

Photos:

<img src="data_readme/labyrinthe_face.jpg" width="300">
<img src="data_readme/labyrinthe_back.jpg" width="300">



### Pepper

Input: The list of words obtained from the maze \
Output: Riddles that indicate which animals to place and where for the vision challenge

Materials:
 - A Pepper robot
 - A computer connected to the robot over Wi‑Fi

Photos:

<img src="data_readme/pepper.jpg" width="250">

You can find the README for the Pepper challenge [here](Pepper_challenge_4/README.md).



### Propeller

Input: Retrieve the propeller and attach it to the motor \
Output: You obtain a 5-digit code used to get the hook in the wire loop challenge (which is locked with a combination padlock)

Game principle: \
Players blow on a propeller attached to a motor. The propeller's rotation is measured and translated into a light progression displayed by 6 red LEDs. To win, players [...]

Materials:
 - An ESP32 Beetle-C6
 - 6 red LEDs
 - 6 resistors of 220 Ω (limit current to protect the LEDs)
 - A servo motor
 - A 3D-printed box
 - A 3D-printed propeller with one side for a magnet and the other side to mount on the motor
 - A 3D-printed motor/propeller adapter

Flowchart \
Here is the flowchart for the propeller challenge: \
<img src="data_readme/algo_helice.png" width="300">

Assembly: \
<img src="data_readme/montage_helice.png" width="300">

Photos:

<img src="data_readme/boite_helice.jpg" width="300">

<img src="data_readme/adaptateur_moteur.jpg" width="100">
<img src="data_readme/adaptateur_helice.jpg" width="109">



### Wire loop

Input: Power to the cables and the code to unlock the padlock \
Output: Lights up one screen

Game principle: \
A metal wire is mounted on a support forming a course. The player holds a hook attached to a handle. The goal is to move the ring from the start to the end of the wire without touching it. If the ring touches the wire, a contact is detected, a sound plays, and the player loses 10 seconds. The player wins if they reach the end of the course.

Materials:
 - Metal wire to form the course
 - ESP32 Beetle-C6: microcontroller to process signals and communicate with the server
 - 470 Ω resistor: limits base current to the transistor
 - NPN transistor (2222A): used to drive the beeper from the ESP32
 - Active beeper: emits a sound when the hook touches the wire
 - Padlock: prevents players from playing before the previous challenge is validated

Technologies used:
1. ESP32 Beetle-C6 \
   Detects contact between the metal wire and the ring.
   Activates the beeper via a GPIO signal when contact is detected.
2. NPN transistor and resistor \
   The active beeper needs a 5V supply, but ESP32 GPIOs output about 3.3V.
   Solution:
   - Use the ESP32 Vin to provide the 5V required by the beeper.
   - Use an NPN transistor (2222A) as a switch to control the beeper.
   - Place a 470 Ω resistor in series with the transistor base to limit current.
3. MQTT communication \
   The ESP32 publishes messages to indicate:
   - Contacts detected between the hook and the wire.
   - Player success when they reach the end of the course (contact with the final ring).
   Example messages:
   - "fail_0:10" for a penalty.
   - "challenge_7" when the course is completed.

Flowchart \
Here is the flowchart for the challenge: \
<img src="data_readme/algo_fil.png" width="300">

Assembly: \
<img src="data_readme/montage_fil.png" width="300">

Photos: \
<img src="data_readme/fil_fer.jpg" width="300">



### Vision

Input: List of animals/objects and clues about which animals to place and where \
Output: Lights up one of the screens for the symbol screens challenge

Materials:
 - A computer
 - A camera
 - Animal figurines
 - A box to position the animals

Photos:

<img src="data_readme/vision_epreuve.gif" width="300">

Flowchart:

Here is the flowchart for the vision challenge:

![Vision](data_readme/algo_vision.png)

You can find the README for the vision challenge [here](Vision_challenge_8/README.md).



### Symbol screens

Input: Screens are activated \
Output: Each screen displays two of the digits of the 4-digit code to open the chest

Materials:
 - 2 ESP32 TTGO displays
 - 8 buttons with 8 × 10k resistors
 - Two 3D-printed enclosures

Photos:

<img src="data_readme/ecrans_symboles.jpg" width="300">
<img src="data_readme/algo_symb.png" width="300">



### Chest

Input: Code provided in two parts by the symbol screens challenge \
Output: The chest opens and grants access to the treasure

Materials:
 - A 3D-printed chest
 - A 3D-printed lid actuated by a servomotor
 - A numeric keypad (matrix keypad Arduino C5235) to enter the code
 - Two LEDs: red when the code is wrong, green when it is correct
 - An SG90 servomotor to open the chest
 - An ESP32 Beetle-C6

Photos:

<img src="data_readme/coffre_ferme.jpg" width="300">
<img src="data_readme/coffre_ouvert.jpg" width="300">

Flowchart:

Here is the flowchart for the chest challenge:

![Chest](data_readme/algo_coffre.png)

You can find the chest README [here](Coffre_challenge_10/README.md).



## Interface

### MQTT server

We use an ESP32 as the MQTT broker connected through the robotics lab Wi‑Fi.

Specifics:

> Connect to the CPE Lyon robotics lab Wi‑Fi `CPE@IDIoTsLab`\
> ESP32 broker IP: `192.168.1.227`\
> Broker port: `1883`\
> Connection secured with username `escape` and password `game`\
> Topic created: `escape_game/challenges`

Commands handled by interface.py on topic `escape_game/challenges`:

 - start : starts the countdown timer
 - fail_x_y : subtract x minutes and y seconds from the timer
 - challenge_x : marks challenge x as completed and may provide clues
 - challenge_10 : chest opened -> stop the timer

When a user completes a challenge, send "challenge_x" (replace x with the challenge number) on the topic:

    # LED game --> "challenge_1"
    # Disconnect the colored cables --> "challenge_2"
    # Weight sensor --> "challenge_3"
    # Pepper --> "challenge_4"
    # Maze --> "challenge_5"
    # Propeller --> "challenge_6"
    # Wire loop --> "challenge_7"
    # Symbol screens --> "challenge_8"
    # Computer vision --> "challenge_9"
    # Chest with servo --> "challenge_10"

Debugging:

To see what the server receives in a Linux terminal:
```bash
mosquitto_sub -h 192.168.1.227 -p 1883 -t escape_game/challenges -u "escape" -P "game"
```

To send a message to the topic from a Linux terminal:
```bash
mosquitto_pub -h 192.168.1.227 -p 1883 -t escape_game/challenges -m "message" -u "escape" -P "game"
```

### Player and developer interfaces

[See the corresponding readme](interfaces/README.md)

## Universe

### Theme: "The Laboratory of the Future: Reactivate Nova"



### Context:
The artificial intelligence Nova, responsible for managing the robots at the RoboGenesis laboratory, was sabotaged and crashed. If it is not reactivated quickly, all systems [...] 

Your mission is to progress through the lab to recover the necessary modules and reactivate Nova. The final key granting access to Nova's main system is locked inside a chest [...]



### Challenge 1: "LED Game"
- Narration: Welcome to the starting room. Nova is trying to restart part of its systems. The test light circuits must be calibrated. Reproduce the light sequences to stabilize the module's energy. Be careful: each mistake may cause a circuit overload.
- Mechanics:
  - LEDs light up in a specific order; players must repeat the sequence by pressing buttons.
- Outcome: When the correct sequence is entered, clues for the next challenge appear on the players' display.



### Challenge 2: "Colored Cables"
- Narration: Power flows are stabilized, but the connections between modules are damaged. The cables have been reconnected randomly. Identify which cables to connect and where to restore power. Follow the clues.
- Mechanics:
  - Multiple colored cables are connected to a panel. Players must follow clues to plug the correct cables in the correct places.
- Outcome: The target weight for the next challenge is displayed.



### Challenge 3: "Weight Sensor"
- Narration: The next energy module is unstable and must be recalibrated. Nova needs a perfect balance of weights on its sensor. Find the correct combination of objects to reach the exact target weight. Errors will prolong calibration.
- Mechanics:
  - Players have several objects of different weights and must reach the target weight shown on a screen.
- Outcome: Once the exact weight is reached, clues for the next challenge appear.



### Challenge 4: "Maze"
- Narration: A critical component for restarting Nova fell into a complex maze. You must retrieve it quickly.
- Mechanics:
  - Players solve the maze.
- Outcome: Once the object is retrieved, it can be used in the next challenge and the list of words helps answer Pepper's questions.



### Challenge 5: "Pepper"
- Narration: Nova, embodied in the Pepper robot, tests your intentions. To earn its trust, you must solve its riddles and follow its instructions.
- Mechanics:
  - Pepper asks questions.
- Outcome: When the correct answers are given, Pepper provides a clue for the next step.



### Challenge 6: "Propeller"
- Narration: The lab cooling system is failing. You must generate enough wind power to reactivate the fans.
- Mechanics: Players blow on a propeller attached to a motor. LEDs indicate progress.
- Outcome: Once enough airflow is generated, a fan activates and a green light turns on, signaling that the lab is stabilized.



### Challenge 7: "Wire Loop"
- Narration: Nova's security system was compromised. A delicate metal wire forms a hazardous path. You must move along it without touching it, or you will trigger alarms.
- Mechanics: Players must guide the ring along the wire without touching it.
- Outcome: Once successful, a screen lights up.



### Challenge 8: "Vision"
- Narration: You activate Nova's vision system. It challenges you to test its capabilities by identifying a set of objects or animals from image fragments.
- Mechanics: Players must place the correct animals in the correct positions.
- Outcome: Once the vision system is validated, a screen lights up.



### Challenge 9: "Symbol Screen"
- Narration: To access Nova's central system, you must synchronize two screens. One player reads symbols while the other selects them correctly.
- Mechanics:
  - Two screens display different symbols. Players communicate to press the correct symbols in the right order.
- Outcome: Once synchronized, a door or light opens, granting access to the chest.



### Challenge 10: "Chest"
- Narration: All necessary data have been recovered. Enter the code to open the chest and access Nova's central module. Do not make a mistake!
- Mechanics:
  - The chest is fitted with a motorized servo and opens only when the correct combination is entered. Clues for the code are distributed across the challenges.
- Outcome: Once the chest is opened, players receive candy.

### End of the game
- Narration: Main systems restored. Data analysis… Success!
Congratulations, repair team. Thanks to your ingenuity, collaboration, and courage, RoboGenesis is saved. The robots are stabilized and the laboratory can resume operations [...]
As a token of gratitude, here is a small reward for your bravery. Remember, the future is still in your hands. Keep inventing, exploring, and protecting.

### Solutions
See how to solve each challenge in the file [solutions.txt]()

## Possible improvements

- Add additional challenges to increase playtime
- Integrate scoring mechanics to encourage competition between teams
- Make the server independent of the robotics lab Wi‑Fi so the game can be played in other locations
- Add more complex puzzles to increase difficulty
- Integrate augmented reality elements for a more immersive experience

## Conclusion

In conclusion, this escape game project was an opportunity to combine our skills in robotics, programming, and electronics in a fun and challenging context.

Each challenge brought technical and creative difficulties. We had to solve issues ranging from mechanical design (e.g., 3D-printed enclosures) to optimization and integration [...]
Finally, this project gave us a concrete vision of how cutting-edge technologies can be integrated into interactive systems to provide an immersive experience. The implementation [...]
