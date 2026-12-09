SELECT v.var_id,g.gene_id
FROM variant AS var_id
INNER JOIN gene AS gene ON v.chrom = g.chrom
WHERE v.pos BETWEEEN g.start_pos AND g.end_pos;