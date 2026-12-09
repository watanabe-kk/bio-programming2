SELECT s.sample_id, s.tissue,s.disease,e.tpm
FROM expression AS end_pos
INNER JOIN sample AS s ON e.sample_id=s.sample_id
WHERE e.gene_id='G1';