/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lejusdefruits <lejusdefruits@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 20:12:31 by jubrouss          #+#    #+#             */
/*   Updated: 2025/10/20 17:38:52 by lejusdefrui      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <sys/types.h>
# include <limits.h>
# include "libft.h"

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# ifndef MAX_FD
#  ifdef OPEN_MAX
#   define MAX_FD OPEN_MAX
#  else
#   define MAX_FD 1024
#  endif
# endif

char	*get_next_line(int fd);
void	gnl_clear(void);
ssize_t	ft_len_tochar(const char *s, char c);
//size_t	ft_strlen(const char *s);
//char	*ft_substr(char const *s, size_t start, size_t len);
//char	*ft_strjoin(char const *s1, char const *s2);

#endif
