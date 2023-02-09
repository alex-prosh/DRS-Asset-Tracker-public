# DRS-Asset-Tracker
Repo for the 2023 AET project.
## Info
https://drive.google.com/drive/folders/1y34g-dSsYWjkSssiH8k793lkfgzmmpEf?usp=share_link  
^ link to last group's drive with important documents and info  
https://docs.google.com/drawings/d/12JcyfOKAtUD6cHFPWKh-MylwpBS9OrZ54gCjBXYaYGg/edit  
^link to design process drawing  
[Simple Website Diagram](https://docs.google.com/drawings/d/1onlEU4ACWTOsR9I72F7V2rXgc8NUiAvHXXboNHRzn9w/edit?usp=sharing)
This is a simple starter website diagram to encapsulate how we could interact with the website to keep track of the assets. This diagram is not up to date and is going to be prone to more edits in the future.
## JSON format
Currently, we plan to send, receive, and store data in JSON format.
```
{
		"Assets": { 
		"1": {
				"Date acquired": "1/5",
				"tag ID": "awrg23fw"
			}, 
			"2": {
				"Date acquired": "11/19",
				"tag ID": "gh65ht5g"
			},
			"3": {
				"Date acquired": "8/6",
				"tag ID": "by6o590g"
			}, 
			"4": {
				"Date acquired": "6/25",
				"tag ID": "mon760n"
			},
			"5": {
				"Date acquired": "3/14",
				"tag ID": "56ybr0rm"
			}
		},
			"Room": {
			"1": "East Office",
			"2": "Null",
			"3": "IT",
			"4": "Break Room",
			"5": "Admin"
			}
}

```



According to the Firebase documentation, we should “flatten” the data as much as possible and avoid nesting data, as nesting means that all child nodes are retrieved when fetching certain data. By flattening or “denormalizing", less data needs to be downloaded with each call meaning a quicker UI and response time. By separating location from asset metadata, you can also easily and quickly find out what assets are in a particular location. The same applies to “isIn” and seeing what assets are in any room and which are not in a room.
