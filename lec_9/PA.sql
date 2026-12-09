
SELECT gene_name, end_pos-start_pos+1 AS gene_length
FROM gene;

SELECT gene_name,start_pos
FROM gene
WHERE chrom='17'
ORDER BY start_pos;

SELECT v.var_id,g.gene_id
FROM variant AS var_id
INNER JOIN gene AS gene ON v.chrom = g.chrom
WHERE v.pos BETWEEEN g.start_pos AND g.end_pos;

SELECT s.sample_id, s.tissue,s.disease,e.tpm
FROM expression AS end_pos
INNER JOIN sample AS s ON e.sample_id=s.sample_id
WHERE e.gene_id='G1';
