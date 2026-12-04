# 🧈 ButterBot
 
A fully 3D-printed, Bluetooth-controlled ButterBot from Rick and Morty, designed and built from scratch.
 
Tank treads for smooth movement, glowing LED eyes for a bit of personality, and gamepad control so driving him feels great.
 
> *"What is my purpose?"*  
> Not sure who ButterBot is?   
 
📺 [Watch the scene](https://www.youtube.com/watch?v=X7HmltUWXgs)   
📚 [Here is the wiki](https://rickandmorty.fandom.com/wiki/Purpose_Robot)
 
![ButterBot final assembled showcase](images/showcase.jpg)
 
## ✨ Highlights
 
- 🛞 **Continuous tank treads** made from printed, interlocking links
- 👀 **LED eyes** (red + blue) you can toggle from the controller
- 🎮 **Gamepad control** over Bluetooth using [Bluepad32](https://github.com/ricardoquesada/bluepad32)
- 🔊 **Optional voice clips** played straight from the ESP32 (no extra audio module needed)
- 🖨️ **Easy print**: PLA at ~15% infill, everything snaps together with M2 screws and a little hot glue
- 🔋 **Rechargeable**: 1200 mAh LiPo with USB-C charging
 
## 🎮 Controls
 
| Input | Action |
|-------|--------|
| **RT** | Forward |
| **LT** | Reverse |
| **X / Y** | Toggle LED eyes |
| **D-Pad** | Trigger voice clips (if audio is wired up) |
 
## 🔌 Under the Hood
 
- **Brain:** ESP32 dev board (38-pin)
- **Drive:** 2× N20 micro gear motors + TB6612FNG motor driver (differential drive)
- **Power:** 1200 mAh LiPo, Type-C charge/boost module, slide switch
- **Extras:** PAM8403 amp + 1.5W speaker (optional), red and blue LEDs
 
![Wiring diagram](images/wiring-diagram.jpg)
 
## 🛠️ Build Peek
 
A look at how he goes together: wiring runs up through the hollow stem and into the head.
 
![Head and face detail](images/head-face-detail.jpg)
 
## ⚠️ Uploading the Code (Read This!)
 
The firmware uses Bluepad32, so you **must** pick the right board in the Arduino IDE or the upload and Bluetooth gamepad won't work properly.
 
**1. Select your ESP32 from the `esp32_bluepad32` section**
 
In the IDE, go to **Tools → Board** and choose your ESP32 from the **`esp32_bluepad32`** group, not the regular `esp32` one.
 
![Selecting the esp32_bluepad32 board package](images/upload-board-package.jpg)
 
**2. Select `ESP32 Dev Module`**
 
Inside that section, pick **ESP32 Dev Module**.
 
![Selecting ESP32 Dev Module](images/upload-board-select.jpg)
 
> 💡 Upload and test the code *before* screwing on the head cover. The project files include one version with audio and one without.
 
## 📖 Full Build Guide
 
The step-by-step instructions are in the guide: **[Project Guide.pdf](Project%20Guide.pdf)**
 
- Full bill of materials and sourcing tips
- 3D-printed parts list
- Complete pinout and wiring guide
- Step-by-step assembly instructions
- Firmware setup (code included in the project files, with and without audio)
 
> 💡 **Tip:** The project isn't as expensive as the shopping list makes it look. Many of the tiny electronics are only sold in bulk packs on Amazon, so the listed total is inflated. A local electronics vendor is usually much cheaper since you can buy parts one at a time. That's where I got most of my parts.
 
