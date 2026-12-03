use std::collections::HashSet;
use std::io::BufRead;
#[derive(Debug, Clone, PartialEq, Eq, Hash)]
struct Point {
    x: usize,
    y: usize,
}
fn main() {
    // load input.txt into 2d vector
    let input = std::fs::File::open("input.txt").unwrap();
    let reader = std::io::BufReader::new(input);
    let mut grid: Vec<Vec<char>> = Vec::new();
    for line in reader.lines() {
        let line = line.unwrap();
        //replace # with 1 and . with 0
        grid.push(line.chars().map(|c| match c {
            '#' => '1',
            '.' => '0',
            _ => c,
        }).collect());
    }

    // print the grid for verification
    let mut points: HashSet<Point> = HashSet::new();
    for (y, row) in grid.iter().enumerate() {
        for (x, &ch) in row.iter().enumerate() {
            print!("{}", ch);
            if ch == '1' {
                points.insert(Point {x, y});
            }
        }
        println!();
    }

    let mut count = 0;
    for i in (1..=grid.len()).rev() {
        println!("i: {}\n", i);
        for j in 0..i {
            let scandim = grid.len() - i;
            let kernel = [
                Point { x: j, y: 0 },
                Point { x: i, y: j },
                Point { x: 0, y: i-j },
                Point { x: i-j, y: i },
            ];
            for y in 0..=scandim {
                for x in 0..=scandim {
                    let start = Point { x, y };
                    if kernel.iter().all(|p| points.contains(&Point { x: start.x + p.x, y: start.y + p.y })) {
                        count += 1;
                    }
                }
            }
        }
    }

    println!("{}", count);


}