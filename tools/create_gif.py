#!/usr/bin/env python3
"""
BBB 2002 Animated GIF Generator
Creates animated GIF from PPM frames using PIL
"""

import os
import sys
from PIL import Image

def create_animated_gif():
    """Create animated GIF from multiple scene frames"""
    output_dir = 'extracted'
    gif_output = os.path.join(output_dir, 'bbb.gif')
    
    # Generate frames - animate participant positions
    frames = []
    W, H = 640, 480
    
    print('[GIF] Generating animated frames...')
    
    # Create 12 frames (one per participant highlighted, or animation cycle)
    for frame_num in range(12):
        # Create base scene
        r, g, b = 135, 206, 235  # Sky blue
        pixels = [(r, g, b) for _ in range(W * H)]
        
        # Ground (green)
        for y in range(H * 2 // 3, H):
            for x in range(W):
                idx = y * W + x
                pixels[idx] = (34, 139, 34)
        
        # Load and overlay house
        house_path = os.path.join(output_dir, 'house.ppm')
        if os.path.exists(house_path):
            try:
                house_img = Image.open(house_path)
                house_w, house_h = house_img.size
                if house_w == 576 and house_h == 288:
                    offset_x = (W - house_w) // 2
                    offset_y = (H - house_h) // 2 - 40
                    # Convert house to RGB if needed
                    if house_img.mode != 'RGB':
                        house_img = house_img.convert('RGB')
                    house_pixels = list(house_img.getdata())
                    
                    # Overlay house
                    for hy in range(house_h):
                        for hx in range(house_w):
                            bx = offset_x + hx
                            by = offset_y + hy
                            if 0 <= bx < W and 0 <= by < H:
                                h_idx = hy * house_w + hx
                                hr, hg, hb = house_pixels[h_idx]
                                # Skip black (transparent)
                                if hr > 5 or hg > 5 or hb > 5:
                                    dst_idx = by * W + bx
                                    pixels[dst_idx] = (hr, hg, hb)
            except Exception as e:
                print(f'[GIF] Warning: Could not load house.ppm: {e}')
        
        # Draw participants with animation highlight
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
        
        start_y = H - 150
        for i in range(12):
            row = i // 4
            col = i % 4
            x = 80 + col * 160
            y = start_y + row * 50
            
            # Animation: bounce the active participant
            y_offset = 0
            if i == frame_num:
                y_offset = -10  # Bounce up
            
            color = participant_colors[i]
            
            # Draw head
            for dy in range(6):
                for dx in range(6):
                    cx, cy = 3, 3
                    dist_sq = (dx - cx)**2 + (dy - cy)**2
                    if dist_sq <= 9:
                        px = x + dx + 5
                        py = y + dy + y_offset
                        if 0 <= px < W and 0 <= py < H:
                            idx = py * W + px
                            pixels[idx] = (255, 200, 150)
            
            # Draw body
            for dy in range(6, 24):
                for dx in range(2, 14):
                    px = x + dx
                    py = y + dy + y_offset
                    if 0 <= px < W and 0 <= py < H:
                        idx = py * W + px
                        # Highlight active participant brighter
                        if i == frame_num:
                            r = min(255, color[0] + 50)
                            g = min(255, color[1] + 50)
                            b = min(255, color[2] + 50)
                            pixels[idx] = (r, g, b)
                        else:
                            pixels[idx] = color
        
        # Convert to PIL Image
        img = Image.new('RGB', (W, H))
        img.putdata(pixels)
        frames.append(img)
    
    # Save animated GIF
    print(f'[GIF] Creating animated GIF: {gif_output}')
    frames[0].save(
        gif_output,
        save_all=True,
        append_images=frames[1:],
        duration=500,  # 500ms per frame
        loop=0  # Loop infinitely
    )
    
    # Verify
    if os.path.exists(gif_output):
        size = os.path.getsize(gif_output)
        print(f'[GIF] Created: {gif_output}')
        print(f'[GIF] Frames: {len(frames)}')
        print(f'[GIF] Size: {size} bytes ({size // 1024} KB)')
        print(f'[GIF] Dimensions: {W}x{H}')
        print(f'[GIF] Duration: 500ms per frame')
        return 0
    else:
        print('[GIF] ERROR: Failed to create GIF')
        return 1

if __name__ == '__main__':
    sys.exit(create_animated_gif())
