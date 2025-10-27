import sys
from pypdf import PdfReader, PdfWriter
import os

def merge_pdfs(pdf_inputs, output_path):
    writer = PdfWriter()

    for item in pdf_inputs:
        parts = item.split('|')
        path = parts[0].strip('"')  # Clean quotes if passed in cmd
        ranges = parts[1:] if len(parts) > 1 else []

        if not os.path.exists(path):
            print(f"⚠️ Skipping missing file: {path}")
            continue

        reader = PdfReader(path)
        num_pages = len(reader.pages)

        if not ranges:
            # Add all pages
            for page in reader.pages:
                writer.add_page(page)
        else:
            for r in ranges:
                r = r.strip().lower()
                if r == "all":
                    # Add all pages
                    for page in reader.pages:
                        writer.add_page(page)
                else:
                    # Handle comma-separated ranges like 1-3,5,8-10
                    for part in r.split(','):
                        part = part.strip()
                        if '-' in part:
                            try:
                                start, end = map(int, part.split('-'))
                                for i in range(start - 1, end):
                                    if 0 <= i < num_pages:
                                        writer.add_page(reader.pages[i])
                            except ValueError:
                                print(f"⚠️ Invalid range '{part}' in {path}")
                        else:
                            try:
                                i = int(part) - 1
                                if 0 <= i < num_pages:
                                    writer.add_page(reader.pages[i])
                            except ValueError:
                                print(f"⚠️ Invalid page number '{part}' in {path}")

    # Save output
    with open(output_path, "wb") as f_out:
        writer.write(f_out)

    print(f"Merged successfully → {output_path}")

if __name__ == "__main__":
    # Example usage:
    # python pdf_merge_backend.py merged.pdf file1.pdf|1-3,5 file2.pdf|all file3.pdf
    if len(sys.argv) < 3:
        print("Usage: python pdf_merge_backend.py output.pdf input1 [input2 ...]")
        sys.exit(1)

    output_pdf = sys.argv[1]
    pdf_inputs = sys.argv[2:]
    merge_pdfs(pdf_inputs, output_pdf)
