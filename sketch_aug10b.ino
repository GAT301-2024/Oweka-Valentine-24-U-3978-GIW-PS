void setup() {
  // import tkinter as tk
import time
import math
import pygame
from PIL import Image, ImageTk

# Clock size parameters
WIDTH = 400
CENTER = WIDTH // 2
CLOCK_RADIUS = CENTER - 20

# Initialize sound
pygame.mixer.init()
try:
    tick_sound = pygame.mixer.Sound("tick.wav")
except Exception:
    tick_sound = None  # Fallback if sound not found

# Create main window
root = tk.Tk()
root.title("Analog Wall Clock")

# Load background image
try:
    bg_image = Image.open("background.jpg").resize((WIDTH, WIDTH), Image.ANTIALIAS)
    bg_photo = ImageTk.PhotoImage(bg_image)
    use_background = True
except Exception:
    use_background = False  # Fallback if image not found

# Create canvas
canvas = tk.Canvas(root, width=WIDTH, height=WIDTH)
canvas.pack()

# Draw background (if available)
def draw_background():
    if use_background:
        canvas.create_image(0, 0, anchor=tk.NW, image=bg_photo)
    else:
        canvas.create_rectangle(0, 0, WIDTH, WIDTH, fill='white')

# Draw clock face
def draw_clock_face():
    draw_background()
    canvas.create_oval(20, 20, WIDTH-20, WIDTH-20, width=4)
    for hour in range(1, 13):
        angle = math.radians((hour / 12) * 360 - 90)
        x = CENTER + math.cos(angle) * (CLOCK_RADIUS - 30)
        y = CENTER + math.sin(angle) * (CLOCK_RADIUS - 30)
        canvas.create_text(x, y, text=str(hour), font=("Helvetica", 14, "bold"), fill="black")

# Draw individual hand
def draw_hand(angle_deg, length, width, color):
    angle_rad = math.radians(angle_deg - 90)
    x = CENTER + length * math.cos(angle_rad)
    y = CENTER + length * math.sin(angle_rad)
    return canvas.create_line(CENTER, CENTER, x, y, width=width, fill=color)

# Update clock every second
def update_clock():
    canvas.delete("hands")  # Clear old hands

    # Get current time
    t = time.localtime()
    hours = t.tm_hour % 12
    minutes = t.tm_min
    seconds = t.tm_sec

    # Calculate angles
    sec_angle = (seconds / 60) * 360
    min_angle = (minutes / 60) * 360 + (seconds / 60) * 6
    hour_angle = (hours / 12) * 360 + (minutes / 60) * 30

    # Draw hands
    canvas.create_line(draw_hand(hour_angle, CLOCK_RADIUS * 0.5, 6, 'black'), tags="hands")
    canvas.create_line(draw_hand(min_angle, CLOCK_RADIUS * 0.75, 4, 'blue'), tags="hands")
    canvas.create_line(draw_hand(sec_angle, CLOCK_RADIUS * 0.9, 2, 'red'), tags="hands")

    # Play tick sound
    if tick_sound:
        tick_sound.play()

    root.after(1000, update_clock)

# Initialize
draw_clock_face()
update_clock()

# Run
root.mainloop()
put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
