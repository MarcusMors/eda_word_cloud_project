
to read 5 lines and truncate big fields:
head -n 5 dataset_2/dev.jsonl | jq 'if has("text") then .text = (.text[0:80] + "...") else . end'

if it doesn't work, perhaps cutting by newline is the problem, try:
jq -c 'if has("text") then .text = (.text[0:80] + "...") else . end' filtered_dev.jsonl | head -n 5

if there are multiple big fields:
jq '
  with_entries(
    if (.key == "text" or .key == "content") and (.value | type == "string")
    then .value |= (.[:100] + "...")
    else .
    end
  )
' data.jsonl
