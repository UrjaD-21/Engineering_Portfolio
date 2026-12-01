import os
from PIL import Image, ImageOps

# --- CONFIGURATION ---
INPUT_DIR = "./frames"      # Folder containing your original PNGs
OUTPUT_DIR = "./"           # Saves the .h files directly into your sketch folder
TARGET_WIDTH = 160          # Screen width in landscape mode
TARGET_HEIGHT = 128         # Screen height in landscape mode
TRANSPARENT_KEY = 0xF81F    # Magenta color key for transparency
# ---------------------

def rgb888_to_rgb565(r, g, b):
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)

def convert_images():
    if not os.path.exists(INPUT_DIR):
        print(f"Creating input directory: '{INPUT_DIR}'")
        os.makedirs(INPUT_DIR)
        print(f"Please drop your PNG frames inside '{INPUT_DIR}' and run the script again.")
        return

    os.makedirs(OUTPUT_DIR, exist_ok=True)
    files = sorted([f for f in os.listdir(INPUT_DIR) if f.lower().endswith(('.png', '.jpg', '.jpeg'))])

    if not files:
        print(f"No image files found in '{INPUT_DIR}'. Add your PNG frames there!")
        return

    for idx, filename in enumerate(files, start=1):
        img_path = os.path.join(INPUT_DIR, filename)
        
        # Open image with RGBA support for transparency
        img = Image.open(img_path).convert("RGBA")
        
        # Intelligently resize and pad to fit TARGET dimensions while preserving aspect ratio
        img_fitted = ImageOps.fit(img, (TARGET_WIDTH, TARGET_HEIGHT), method=Image.Resampling.LANCZOS, centering=(0.5, 0.5))
        
        # Create a new blank canvas matching the screen size
        canvas = Image.new("RGBA", (TARGET_WIDTH, TARGET_HEIGHT), (0, 0, 0, 255))
        
        # Center the fitted image onto the canvas
        paste_x = (TARGET_WIDTH - img_fitted.width) // 2
        paste_y = (TARGET_HEIGHT - img_fitted.height) // 2
        canvas.paste(img_fitted, (paste_x, paste_y), img_fitted)

        array_name = f"frame{idx}_map"
        header_name = f"frame{idx}.h"
        header_path = os.path.join(OUTPUT_DIR, header_name)

        pixels = []
        for y in range(TARGET_HEIGHT):
            for x in range(TARGET_WIDTH):
                r, g, b, a = canvas.getpixel((x, y))
                
                # Handle transparency
                if a < 128:
                    val = TRANSPARENT_KEY
                else:
                    val = rgb888_to_rgb565(r, g, b)
                    if val == TRANSPARENT_KEY:
                        val = 0xF81E # Prevent color collision with transparency key
    
                        # Keep this active so the 16-bit bytes match ST7735 expectations
                        val = ((val >> 8) & 0x00FF) | ((val << 8) & 0xFF00)

                pixels.append(f"0x{val:04X}")

        # Write Adafruit-compatible C header file
        with open(header_path, "w") as f:
            f.write(f"#ifndef FRAME{idx}_H\n")
            f.write(f"#define FRAME{idx}_H\n\n")
            f.write("#include <Arduino.h>\n\n")
            f.write(f"const uint16_t {array_name}[] = {{\n  ")

            line_count = 0
            for p in pixels:
                f.write(f"{p}, ")
                line_count += 1
                if line_count >= 12:
                    f.write("\n  ")
                    line_count = 0

            f.write("\n};\n\n")
            f.write(f"#endif\n")

        print(f"Successfully processed & fitted: {filename} -> {header_name}")

if __name__ == "__main__":
    convert_images()
