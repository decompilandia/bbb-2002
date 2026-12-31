#!/usr/bin/env python3
"""
BBB 2002 Composite Scene Generator
Creates 640x480 composite PPM with house + participants sprites
"""

import os
import sys

def read_ppm(path):
    """Read PPM file (P3 ASCII or P6 binary), return (w, h, pixels)"""
    with open(path, 'rb') as f:
        header = f.readline().decode('ascii', errors='ignore').strip()
        if header not in ('P3', 'P6'):
            raise ValueError(f"Not a valid PPM: {path}")
        
        # Skip comments
        line = f.readline().decode('ascii', errors='ignore')
        while line.startswith('#'):
            line = f.readline().decode('ascii', errors='ignore')
        
        # Parse dimensions
        dims = line.strip().split()
        w, h = int(dims[0]), int(dims[1])
        
        # Max val
        maxval_line = f.readline().decode('ascii', errors='ignore').strip()
        maxval = int(maxval_line)
        
        # Read pixel data
        if header == 'P6':
            # Binary format
            data = f.read(w * h * 3)
            pixels = []
            for i in range(0, len(data), 3):
                r, g, b = data[i], data[i+1], data[i+2]
                pixels.append((r, g, b))
        else:
            # P3 ASCII
            data = f.read().decode('ascii', errors='ignore')
            values = list(map(int, data.split()))
            pixels = [(values[i], values[i+1], values[i+2]) 
                      for i in range(0, len(values), 3)]
        
        return w, h, pixels

def write_ppm(path, w, h, pixels):
    """Write PPM file (P6 binary)"""
    with open(path, 'wb') as f:
        f.write(f'P6\n{w} {h}\n255\n'.encode('ascii'))
        for r, g, b in pixels:
            f.write(bytes([r, g, b]))

def create_solid_color(w, h, r, g, b):
    """Create solid color image"""
    return [(r, g, b) for _ in range(w * h)]

def overlay_sprite(base_pixels, base_w, base_h, sprite_pixels, sprite_w, sprite_h, x, y):
    """Overlay sprite onto base at position (x, y), top-left aligned"""
    for sy in range(sprite_h):
        for sx in range(sprite_w):
            bx = x + sx
            by = y + sy
            if 0 <= bx < base_w and 0 <= by < base_h:
                src_idx = sy * sprite_w + sx
                if src_idx < len(sprite_pixels):
                    r, g, bb = sprite_pixels[src_idx]
                    # Skip black (transparent)
                    if r > 5 or g > 5 or bb > 5:
                        dst_idx = by * base_w + bx
                        base_pixels[dst_idx] = (r, g, bb)

def draw_house(pixels, w, h, x, y):
    """Draw simple house sprite procedurally"""
    # House body (brown)
    for dy in range(24, 48):
        for dx in range(8, 56):
            px, py = x + dx, y + dy
            if 0 <= px < w and 0 <= py < h:
                idx = py * w + px
                pixels[idx] = (139, 69, 19)
    
    # Roof (red)
    for dy in range(24):
        half_width = 24 - dy
        for dx in range(-half_width, half_width + 1):
            px, py = x + 32 + dx, y + dy
            if 0 <= px < w and 0 <= py < h:
                idx = py * w + px
                pixels[idx] = (178, 34, 34)
    
    # Door (dark brown)
    for dy in range(32, 48):
        for dx in range(26, 38):
            px, py = x + dx, y + dy
            if 0 <= px < w and 0 <= py < h:
                idx = py * w + px
                pixels[idx] = (80, 40, 20)

def draw_participant(pixels, w, h, x, y, color):
    """Draw simple participant sprite (16x24 pixels)"""
    r, g, b = color
    # Head (circle-ish)
    for dy in range(6):
        for dx in range(6):
            # Simple circle approximation
            cx, cy = 3, 3
            dist_sq = (dx - cx)**2 + (dy - cy)**2
            if dist_sq <= 9:
                px, py = x + dx + 5, y + dy
                if 0 <= px < w and 0 <= py < h:
                    idx = py * w + px
                    # Skin tone
                    pixels[idx] = (255, 200, 150)
    
    # Body (colored shirt)
    for dy in range(6, 24):
        for dx in range(2, 14):
            px, py = x + dx, y + dy
            if 0 <= px < w and 0 <= py < h:
                idx = py * w + px
                pixels[idx] = (r, g, b)

def main():
    OUTPUT_W, OUTPUT_H = 640, 480
    output_path = 'extracted/scene.ppm'
    
    # Create base scene (sky blue background)
    pixels = create_solid_color(OUTPUT_W, OUTPUT_H, 135, 206, 235)
    
    # Ground (bottom third - green)
    for y in range(OUTPUT_H * 2 // 3, OUTPUT_H):
        for x in range(OUTPUT_W):
            idx = y * OUTPUT_W + x
            # Grass green
            pixels[idx] = (34, 139, 34)
    
    # Draw composite house (centered)
    # 10x8 grid of iso tiles at 64x48 each
    try:
        house_w, house_h, house_px = read_ppm('extracted/house.ppm')
        if house_w == 576 and house_h == 288:
            # Scale/center in 640x480
            offset_x = (OUTPUT_W - house_w) // 2
            offset_y = (OUTPUT_H - house_h) // 2 - 40
            overlay_sprite(pixels, OUTPUT_W, OUTPUT_H, 
                          house_px, house_w, house_h,
                          offset_x, offset_y)
        else:
            # Fallback: draw procedural house
            draw_house(pixels, OUTPUT_W, OUTPUT_H, 288, 200)
    except:
        # Fallback: draw procedural house
        draw_house(pixels, OUTPUT_W, OUTPUT_H, 288, 200)
    
    # Draw 12 participants (3 rows of 4, with unique colors)
    participant_colors = [
        (255, 0, 0),      # Red
        (0, 255, 0),      # Green
        (0, 0, 255),      # Blue
        (255, 255, 0),    # Yellow
        (255, 0, 255),    # Magenta
        (0, 255, 255),    # Cyan
        (255, 128, 0),    # Orange
        (128, 0, 255),    # Purple
        (0, 128, 255),    # Light blue
        (255, 128, 128),  # Pink
        (128, 255, 128),  # Light green
        (128, 128, 128),  # Gray
    ]
    
    participant_names = [
        'Marcelo', 'Vanessa', 'Pedro', 'Thais',
        'Rodrigo', 'Gisele', 'Bruno', 'Carla',
        'Lucas', 'Patricia', 'Andre', 'Fernanda'
    ]
    
    start_y = OUTPUT_H - 150
    for i in range(12):
        row = i // 4
        col = i % 4
        x = 80 + col * 160
        y = start_y + row * 50
        draw_participant(pixels, OUTPUT_W, OUTPUT_H, x, y, participant_colors[i])
    
    # Write output
    os.makedirs('extracted', exist_ok=True)
    write_ppm(output_path, OUTPUT_W, OUTPUT_H, pixels)
    
    # Verify
    size = os.path.getsize(output_path)
    print(f'[SCENE] Created: {output_path}')
    print(f'[SCENE] Dimensions: {OUTPUT_W}x{OUTPUT_H}')
    print(f'[SCENE] Size: {size} bytes')
    
    # Verify nonzero content
    non_zero = sum(1 for r, g, b in pixels if r > 0 or g > 0 or b > 0)
    print(f'[SCENE] Non-zero pixels: {non_zero}/{OUTPUT_W * OUTPUT_H}')
    
    return 0

if __name__ == '__main__':
    sys.exit(main())
