import json
import re
import os
import sys
from pathlib import Path
from docling.document_converter import DocumentConverter

def parse_md_tables(md_content):
    """
    Parses Markdown tables from the content and returns them as a list of lists.
    """
    tables = []
    lines = md_content.split('\n')
    current_table = []
    in_table = False
    
    for line in lines:
        if '|' in line:
            if re.match(r'^\s*\|[:\-\s|]+\|\s*$', line):
                in_table = True
                continue
            
            cells = [cell.strip() for cell in line.split('|')]
            if cells[0] == '': cells = cells[1:]
            if cells and cells[-1] == '': cells = cells[:-1]
            
            if cells:
                current_table.append(cells)
                in_table = True
        else:
            if in_table and current_table:
                tables.append(current_table)
                current_table = []
                in_table = False
    
    if current_table:
        tables.append(current_table)
        
    return tables

def normalize_mode_name(name):
    """
    Normalizes mode names for better merging.
    """
    name = re.sub(r'\s+', ' ', name).strip()
    return name

def canonical_name(name):
    """
    Returns a canonical version of the name for matching purposes.
    """
    c = name.lower()
    c = re.sub(r'[^a-z0-9]', '', c) # Remove all non-alphanumeric
    return c

def clean_vis_code(vis):
    """
    Cleans VIS codes by removing footnotes like 'a', 'b', 'c', etc.
    """
    if vis == "Unknown" or vis == "?" or not vis:
        return "Unknown"
    vis = re.sub(r'\s*[a-f]\b', '', vis)
    return vis.strip()

def find_best_match(name, modes):
    """
    Finds the best match for a name in the existing modes list using canonical matching.
    """
    c_name = canonical_name(name)
    for m in modes:
        c_existing = canonical_name(m['name'])
        if c_name == c_existing:
            return m
        if c_name.endswith(c_existing) or c_existing.endswith(c_name):
            # Check if it's a significant match (at least 3 chars)
            if len(c_name) > 2 and len(c_existing) > 2:
                return m
    return None

def extract_from_content(md_content, existing_modes):
    tables = parse_md_tables(md_content)
    modes = existing_modes
    
    last_system = ""

    for table in tables:
        if not table: continue
        headers = [h.lower() for h in table[0]]
        
        idx_system = -1
        idx_mode = -1
        idx_res = -1
        idx_color = -1
        idx_vis = -1
        idx_lines = -1
        idx_cols = -1
        
        for i, h in enumerate(headers):
            if 'system' in h: idx_system = i
            elif 'mode' in h: idx_mode = i
            elif 'resolution' in h: idx_res = i
            elif 'color' in h or 'sequence' in h or 'format' in h: idx_color = i
            elif 'vis' in h: idx_vis = i
            elif 'lines' in h: idx_lines = i
            elif 'columns' in h: idx_cols = i
            
        if idx_mode == -1 and idx_system == -1: continue
        
        for row in table[1:]:
            if len(row) <= max(idx_mode, idx_system): continue
            
            system = row[idx_system] if idx_system != -1 and len(row) > idx_system else ""
            mode_name = row[idx_mode] if idx_mode != -1 and len(row) > idx_mode else ""
            
            if not system and not mode_name: continue
            if (system + mode_name).lower() == 'name' or '---' in (system + mode_name): continue
            
            if system:
                last_system = system
            
            full_name = mode_name
            if last_system and last_system.lower() not in mode_name.lower():
                if mode_name:
                    full_name = f"{last_system} {mode_name}"
                else:
                    full_name = last_system
            
            full_name = normalize_mode_name(full_name)
            
            resolution = "Unknown"
            if idx_res != -1 and len(row) > idx_res and row[idx_res] != "Unknown":
                resolution = row[idx_res]
            elif idx_lines != -1 and idx_cols != -1 and len(row) > max(idx_lines, idx_cols):
                if row[idx_cols] != "Unknown" and row[idx_lines] != "Unknown":
                    resolution = f"{row[idx_cols]} x {row[idx_lines]}"
            
            vis_code = clean_vis_code(row[idx_vis]) if idx_vis != -1 and len(row) > idx_vis else "Unknown"
            color_info = row[idx_color] if idx_color != -1 and len(row) > idx_color else "Unknown"

            match = find_best_match(full_name, modes)
            
            if match:
                if len(full_name) > len(match['name']):
                    match['name'] = full_name
                
                if (match['resolution'] == "Unknown" or not match['resolution']) and resolution != "Unknown":
                    match['resolution'] = resolution
                if (match['color_info'] == "Unknown" or not match['color_info']) and color_info != "Unknown":
                    match['color_info'] = color_info
                if (match['vis_code'] == "Unknown" or match['vis_code'] == "?" or match['vis_code'] == "Unknown") and vis_code != "Unknown":
                    match['vis_code'] = vis_code
            else:
                modes.append({
                    "name": full_name,
                    "resolution": resolution,
                    "color_info": color_info,
                    "vis_code": vis_code
                })
    return modes

def update_sstv_list(pdf_paths, json_path, md_path):
    modes = []
    
    for pdf_path in pdf_paths:
        raw_md_path = Path(pdf_path).with_suffix(".raw.md")
        
        if not os.path.exists(raw_md_path):
            print(f"Converting {pdf_path} to markdown...")
            converter = DocumentConverter()
            result = converter.convert(pdf_path)
            md_content = result.document.export_to_markdown()
            with open(raw_md_path, "w", encoding="utf-8") as f:
                f.write(md_content)
        else:
            print(f"Using existing markdown from {raw_md_path}")
            with open(raw_md_path, "r", encoding="utf-8") as f:
                md_content = f.read()

        modes = extract_from_content(md_content, modes)

    # Post-processing manual fixes and normalization
    for mode in modes:
        if "FAX480" in mode['name']: mode['vis_code'] = "85"
        if "Robot" in mode['name'] and "color" in mode['name'].lower():
            if "36" in mode['name'] or "12" in mode['name']:
                mode['subsampling'] = "YCrCb 4:2:0"
            elif "72" in mode['name'] or "24" in mode['name']:
                mode['subsampling'] = "YCrCb 4:2:2"
        mode['resolution'] = mode['resolution'].replace('×', 'x')
        mode['vis_code'] = clean_vis_code(mode['vis_code'])

    # Filter out empty or header rows that slipped through
    modes = [m for m in modes if m['name'].lower() != "mode name" and m['name'].lower() != "system"]

    # Save JSON
    with open(json_path, "w", encoding="utf-8") as f:
        json.dump(modes, f, indent=4)
    print(f"Updated data saved to {json_path}")

    # Generate Markdown Summary
    md_summary = "# SSTV Mode Specifications Summary\n\n"
    md_summary += "| Mode | Resolution | Color Info | VIS Code |\n"
    md_summary += "| :--- | :--- | :--- | :--- |\n"
    
    for mode in sorted(modes, key=lambda x: x['name']):
        md_summary += f"| {mode['name']} | {mode['resolution']} | {mode['color_info']} | {mode['vis_code']} |\n"
    
    with open(md_path, "w", encoding="utf-8") as f:
        f.write(md_summary)
    print(f"Updated markdown summary saved to {md_path}")

if __name__ == "__main__":
    pdf_inputs = ["docs/sstv_04.pdf", "docs/sstv_05.pdf"]
    json_output = "docs/sstv_modes.json"
    md_output = "docs/sstv_modes.md"
    
    update_sstv_list(pdf_inputs, json_output, md_output)
