#!/usr/bin/env python3
"""
Extract audio from BBBSOUND.DAT and BBBMUSIC.DAT
Converts to WAV files in extracted/audio/
"""
import struct
import os
import wave
from pathlib import Path

def create_wav_header(data_size, sample_rate=22050, bits_per_sample=16, num_channels=1):
    """Create WAV file header"""
    byte_rate = sample_rate * num_channels * bits_per_sample // 8
    block_align = num_channels * bits_per_sample // 8
    
    header = bytearray()
    header.extend(b'RIFF')
    header.extend(struct.pack('<I', 36 + data_size))
    header.extend(b'WAVE')
    header.extend(b'fmt ')
    header.extend(struct.pack('<I', 16))  # fmt chunk size
    header.extend(struct.pack('<H', 1))   # audio format (1 = PCM)
    header.extend(struct.pack('<H', num_channels))
    header.extend(struct.pack('<I', sample_rate))
    header.extend(struct.pack('<I', byte_rate))
    header.extend(struct.pack('<H', block_align))
    header.extend(struct.pack('<H', bits_per_sample))
    header.extend(b'data')
    header.extend(struct.pack('<I', data_size))
    
    return bytes(header)

def parse_sound_entries(data):
    """Parse BBBSOUND.DAT entries starting at 0x200"""
    entries = []
    offset = 0x200
    
    # Look for entry markers: 0x44 0x00 0x00 0x00 (236, 16-bit = 44)
    while offset < len(data) - 64:
        # Check for entry pattern
        if data[offset:offset+4] == b'\x44\x00\x00\x00':
            # Entry structure (32 bytes):
            # Bytes 0-3: marker (0x44 0x00 0x00 0x00)
            # Bytes 4-7: unknown
            # Bytes 8-11: data offset (little-endian)
            # Bytes 12-15: unknown
            # Bytes 16-17: unknown (0x0a 0x00)
            # ...
            # Bytes 24-27: sample rate multiplier? (0x03 0x00 0x00 0x00)
            # Bytes 28-31: size or marker
            
            data_offset = struct.unpack('<I', data[offset+8:offset+12])[0]
            
            # Find next entry to calculate size
            next_offset = offset + 32
            while next_offset < len(data) - 64:
                if data[next_offset:next_offset+4] == b'\x44\x00\x00\x00':
                    break
                next_offset += 32
            
            if next_offset < len(data) and next_offset > offset + 32:
                # Calculate size from next entry's offset
                next_data_offset = struct.unpack('<I', data[next_offset+8:next_offset+12])[0]
                size = next_data_offset - data_offset
            else:
                # Last entry or single entry - estimate size
                size = len(data) - 0x200 - data_offset
            
            entries.append({
                'entry_offset': offset,
                'data_offset': data_offset + 0x200,  # Adjust for header
                'size': size,
                'index': len(entries)
            })
        
        offset += 32
        if len(entries) >= 68:  # Found pattern suggests 68 entries
            break
    
    return entries

def parse_music_entries(data):
    """Parse BBBMUSIC.DAT entries"""
    entries = []
    
    # Music has different structure: 0x28 count at 0x20, then entries starting at 0x28
    count = struct.unpack('<I', data[0x20:0x24])[0]
    
    # Offset table appears to start at 0x28
    offset_table_start = 0x28
    
    for i in range(min(count, 100)):  # Limit to reasonable count
        entry_offset = offset_table_start + i * 4
        if entry_offset + 4 > len(data):
            break
        
        data_offset = struct.unpack('<I', data[entry_offset:entry_offset+4])[0]
        if data_offset == 0:
            continue
        
        # Calculate size from next entry
        if i < count - 1:
            next_offset = struct.unpack('<I', data[offset_table_start + (i+1)*4:offset_table_start + (i+1)*4 + 4])[0]
            size = next_offset - data_offset
        else:
            size = len(data) - data_offset
        
        entries.append({
            'data_offset': data_offset,
            'size': size,
            'index': i
        })
    
    return entries

def extract_audio():
    """Main extraction function"""
    
    # Create output directory
    output_dir = Path('extracted/audio')
    output_dir.mkdir(parents=True, exist_ok=True)
    
    total_count = 0
    total_duration = 0.0
    results = []
    
    # Process BBBSOUND.DAT
    sound_path = Path('extracted/BBBSOUND.DAT')
    if sound_path.exists():
        print("Processing BBBSOUND.DAT...")
        with open(sound_path, 'rb') as f:
            data = f.read()
        
        entries = parse_sound_entries(data)
        print(f"Found {len(entries)} sound entries")
        
        for entry in entries:
            idx = entry['index']
            offset = entry['data_offset']
            size = entry['size']
            
            if offset + size > len(data):
                size = len(data) - offset
            
            if size <= 0 or size > 100*1024*1024:
                continue
            
            # Extract audio data
            audio_data = data[offset:offset+size]
            
            # Create WAV file
            wav_path = output_dir / f'sound_{idx:02d}.wav'
            
            wav_header = create_wav_header(len(audio_data))
            with open(wav_path, 'wb') as wav_file:
                wav_file.write(wav_header)
                wav_file.write(audio_data)
            
            # Calculate duration (22050 Hz, 16-bit mono)
            duration = len(audio_data) / (22050 * 1 * 2)
            total_duration += duration
            total_count += 1
            
            results.append({
                'file': str(wav_path),
                'size': len(audio_data),
                'duration': duration
            })
            
            if idx < 5 or idx % 10 == 0:
                print(f"  Extracted: {wav_path.name} ({len(audio_data)} bytes, {duration:.2f}s)")
    
    # Process BBBMUSIC.DAT
    music_path = Path('extracted/BBBMUSIC.DAT')
    if music_path.exists():
        print("\nProcessing BBBMUSIC.DAT...")
        with open(music_path, 'rb') as f:
            data = f.read()
        
        entries = parse_music_entries(data)
        print(f"Found {len(entries)} music entries")
        
        for entry in entries:
            idx = entry['index']
            offset = entry['data_offset']
            size = entry['size']
            
            if offset + size > len(data):
                size = len(data) - offset
            
            if size <= 0:
                continue
            
            # Extract audio data
            audio_data = data[offset:offset+size]
            
            # Create WAV file
            wav_path = output_dir / f'music_{idx:02d}.wav'
            
            wav_header = create_wav_header(len(audio_data))
            with open(wav_path, 'wb') as wav_file:
                wav_file.write(wav_header)
                wav_file.write(audio_data)
            
            # Calculate duration
            duration = len(audio_data) / (22050 * 1 * 2)
            total_duration += duration
            total_count += 1
            
            results.append({
                'file': str(wav_path),
                'size': len(audio_data),
                'duration': duration
            })
            
            if idx < 5 or idx % 10 == 0:
                print(f"  Extracted: {wav_path.name} ({len(audio_data)} bytes, {duration:.2f}s)")
    
    # Summary
    print(f"\n{'='*60}")
    print(f"EXTRACTION COMPLETE")
    print(f"{'='*60}")
    print(f"Total files: {total_count}")
    print(f"Total duration: {total_duration:.2f} seconds ({total_duration/60:.2f} minutes)")
    print(f"Output directory: {output_dir}")
    
    return results

if __name__ == '__main__':
    extract_audio()
