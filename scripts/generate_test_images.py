from PIL import Image, ImageDraw
import os
import glob

def generate_color_bars(width, height):
    """
    Generates a standard 8-color bar pattern.
    Colors: White, Yellow, Cyan, Green, Magenta, Red, Blue, Black
    """
    img = Image.new('RGB', (width, height))
    draw = ImageDraw.Draw(img)
    
    colors = [
        (255, 255, 255), # White
        (255, 255, 0),   # Yellow
        (0, 255, 255),   # Cyan
        (0, 255, 0),     # Green
        (255, 0, 255),   # Magenta
        (255, 0, 0),     # Red
        (0, 0, 255),     # Blue
        (0, 0, 0)        # Black
    ]
    
    bar_num = len(colors)
    bar_width = width // bar_num
    
    for i, color in enumerate(colors):
        x0 = i * bar_width
        x1 = (i + 1) * bar_width if i < bar_num - 1 else width
        draw.rectangle([x0, 0, x1, height], fill=color)
        
    return img

def generate_gray_bars(width, height):
    """
    Generates a 16-step grayscale bar pattern.
    """
    img = Image.new('L', (width, height))
    draw = ImageDraw.Draw(img)
    
    steps = 16
    bar_width = width // steps
    
    for i in range(steps):
        gray_val = int((255 / (steps - 1)) * i)
        x0 = i * bar_width
        x1 = (i + 1) * bar_width if i < steps - 1 else width
        draw.rectangle([x0, 0, x1, height], fill=gray_val)
        
    return img

def main():
    output_dir = "inputs"
    if not os.path.exists(output_dir):
        os.makedirs(output_dir)
    else:
        # Clean up existing test images
        for f in glob.glob(os.path.join(output_dir, "test_*")):
            os.remove(f)
        
    # Resolutions for color modes (PPM)
    # Refined based on updated supported.md
    color_resolutions = [
        (320, 256), # Martin M1, Scottie S1, Scottie DX
        (160, 256), # Martin M2, Scottie S2
        (320, 128), # Martin M3, Scottie S3
        (160, 128), # Martin M4, Scottie S4
        (160, 120), # Robot Color 12, 24
        (320, 240), # Robot Color 36, 72, PD-50, PD-90
        (640, 480), # PD-120, PD-180, PD-240
        (512, 384)  # PD-160
    ]
    
    # Resolutions for B&W modes (PGM)
    bw_resolutions = [
        (160, 120), # Robot B&W 8, 12
        (320, 240)  # Robot B&W 24, 36
    ]
    
    print("Generating color test images (PPM)...")
    for w, h in color_resolutions:
        img = generate_color_bars(w, h)
        filename = f"test_{w}x{h}.ppm"
        filepath = os.path.join(output_dir, filename)
        img.save(filepath)
        print(f"  Saved {filepath}")
        
    print("Generating B&W test images (PGM)...")
    for w, h in bw_resolutions:
        img = generate_gray_bars(w, h)
        filename = f"test_{w}x{h}.pgm"
        filepath = os.path.join(output_dir, filename)
        img.save(filepath)
        print(f"  Saved {filepath}")

if __name__ == "__main__":
    main()
