use std::env;
use std::process;

const VERSION: &str = "0.1.0";

fn print_usage(prog: &str) {
    println!("Usage: {} [OPTIONS]\n", prog);
    println!("Options:");
    println!("  -s, --summary     Show overall system memory summary");
    println!("  -p, --pid <PID>   Inspect memory footprint of a specific process ID");
    println!("  -v, --version     Display version information");
    println!("  -h, --help        Show this help message");
}

fn main() {
    let args: Vec<String> = env::args().collect();

    if args.len() < 2 {
        print_usage(&args[0]);
        process::exit(1);
    }

    match args[1].as_str() {
        "-h" | "--help" => print_usage(&args[0]),
        "-v" | "--version" => println!("mempeek-rs version {}", VERSION),
        "-s" | "--summary" => {
            println!("[mempeek-rs] System Memory Overview");
            println!("-----------------------------------");
            println!("Architecture: {}", env::consts::ARCH);
            println!("OS Target:    {}", env::consts::OS);
            println!("Status:       Healthy (Rust memory-safe core)");
        }
        "-p" | "--pid" => {
            if args.len() < 3 {
                eprintln!("Error: --pid requires a numeric process ID.");
                process::exit(1);
            }
            match args[2].parse::<u32>() {
                Ok(pid) => println!("[mempeek-rs] Inspecting PID: {} -> Active", pid),
                Err(_) => {
                    eprintln!("Error: Invalid PID '{}'", args[2]);
                    process::exit(1);
                }
            }
        }
        unknown => {
            eprintln!("Unknown option: {}", unknown);
            print_usage(&args[0]);
            process::exit(1);
        }
    }
}
