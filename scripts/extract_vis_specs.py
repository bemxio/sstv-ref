from docling.document_converter import DocumentConverter
from pathlib import Path

def extract_pdf(input_path, output_path):
    converter = DocumentConverter()
    result = converter.convert(input_path)
    md_content = result.document.export_to_markdown()
    
    with open(output_path, "w", encoding="utf-8") as f:
        f.write(md_content)
    print(f"Extracted content saved to {output_path}")

if __name__ == "__main__":
    input_pdf = Path("docs/sstv_03.pdf")
    output_md = Path("docs/sstv_03.raw.md")
    extract_pdf(input_pdf, output_md)
