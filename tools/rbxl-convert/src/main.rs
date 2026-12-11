use std::{env, fs::File, io::{BufReader, BufWriter}, path::Path};

fn run() -> Result<(), Box<dyn std::error::Error>> {
    let args: Vec<String> = env::args().collect();
    if args.len() != 3 {
        eprintln!("Usage: rbxl-convert <input.rbxl> <output.rbxlx>");
        std::process::exit(2);
    }
    let input = Path::new(&args[1]);
    let output = Path::new(&args[2]);
    let source = BufReader::new(File::open(input)?);
    let dom = rbx_binary::from_reader(source)?;
    let refs = dom.root().children();
    let destination = BufWriter::new(File::create(output)?);
    rbx_xml::to_writer_default(destination, &dom, refs)?;
    eprintln!("Decoded {} root instances from {}", refs.len(), input.display());
    Ok(())
}
fn main() {
    if let Err(error) = run() {
        eprintln!("RBXL decode failed: {error}");
        std::process::exit(1);
    }
}
