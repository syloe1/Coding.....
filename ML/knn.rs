use std::collections::{BinaryHeap, HashMap};

#[derive(Debug, Clone)]
struct Point {
    features: Vec<f64>,
    label: usize,
}

#[derive(Debug, Clone, PartialEq)]
struct Neighbor {
    dist: f64,
    label: usize,
}

// BinaryHeap 是大顶堆，我们要把【距离大的放堆顶】，超过 k 时删掉最远的
impl Eq for Neighbor {}
impl Ord for Neighbor {
    fn cmp(&self, other: &Self) -> std::cmp::Ordering {
        // self.dist 大 → 排在前面（堆顶）
        self.dist.partial_cmp(&other.dist).unwrap()
    }
}
impl PartialOrd for Neighbor {
    fn partial_cmp(&self, other: &Self) -> Option<std::cmp::Ordering> {
        Some(self.cmp(other))
    }
}

fn euclidean(a: &[f64], b: &[f64]) -> f64 {
    a.iter()
        .zip(b.iter())
        .map(|(x, y)| (x - y).powi(2))
        .sum::<f64>()
        .sqrt()
}

fn knn_predict(train: &[Point], query: &[f64], k: usize) -> usize {
    let mut heap = BinaryHeap::new();

    for p in train {
        let d = euclidean(&p.features, query);
        heap.push(Neighbor {
            dist: d,
            label: p.label,
        });
        if heap.len() > k {
            heap.pop();
        }
    }

    let mut count = HashMap::new();
    for nb in heap {
        *count.entry(nb.label).or_insert(0) += 1;
    }
    count
        .into_iter()
        .max_by_key(|&(_, v)| v)
        .map(|(l, _)| l)
        .unwrap()
}

fn main() {
    let train = vec![
        Point {
            features: vec![0.0, 0.0],
            label: 0,
        },
        Point {
            features: vec![0.1, 0.2],
            label: 0,
        },
        Point {
            features: vec![3.0, 3.0],
            label: 1,
        },
        Point {
            features: vec![3.1, 2.9],
            label: 1,
        },
    ];

    let query = &[2.8, 3.1];
    let k = 3;
    let pred = knn_predict(&train, query, k);
    println!("预测标签：{}", pred);
}
